import math
import numpy as np
import raylib_nb as rl
from dataclasses import dataclass
from openpilot.common.constants import CV
from openpilot.selfdrive.ui.mici.onroad import DIMMED_ICON_ALPHA, glow_highlight_texture
from openpilot.selfdrive.ui.mici.onroad.confidence_ball import SHADOW_ALPHA, SHADOW_OFFSET, SHADOW_SIGMA
from openpilot.selfdrive.ui.mici.onroad.status import StatusFade, lerp_color
from openpilot.selfdrive.ui.mici.onroad.torque_bar import TorqueBar
from openpilot.selfdrive.ui.ui_state import ui_state, UIStatus, ChestnutState
from openpilot.system.ui.lib.application import gui_app, FontWeight
from openpilot.system.ui.lib.multilang import tr
from openpilot.system.ui.lib.text_measure import measure_text_cached
from openpilot.system.ui.widgets import Widget
from openpilot.common.filter_simple import FirstOrderFilter
from openpilot.common.swaglog import cloudlog


# Constants
SET_SPEED_NA = 255
KM_TO_MILE = 0.621371
CRUISE_DISABLED_CHAR = '–'

SET_SPEED_PERSISTENCE = 2.5  # seconds
# VBSM_HUD: how long the chestnut status icon lingers after a state change, so the state is readable. It pops up in the
# side panel's set-speed slot for this long, in place of the set speed or the wheel, then gives the slot back.
CHESTNUT_PERSISTENCE = 6.0  # seconds
# VBSM_HUD: a +/- press (a change from one set speed to another) ends the pop-up, so the number being adjusted always
# shows; not within this long of the pop-up starting, so a SET that engages (and replaces a retained speed) keeps it
CHESTNUT_SET_GRACE = 1.0  # seconds
WHEEL_SIZE = 52
WHEEL_WHITE = rl.Color(255, 255, 255, 255)
WHEEL_GREEN = rl.Color(0, 255, 64, 255)
WHEEL_ORANGE = rl.Color(255, 115, 0, 255)
# VBSM_HUD: the set speed takes the steering wheel's slot in the side panel
WHEEL_SPEED_FONT_SIZE = 46  # two digits come out about as wide as the 72 px panel lets a turning number be
WHEEL_SPEED_MAX_WIDTH = 58  # px: three digits shrink to this
WHEEL_SPEED_SUPERSAMPLE = 2  # text drawn into a texture gets hard edges: draw it at twice the size, show it at half
WHEEL_SPEED_GLOW = 0.2  # share of white in the engaged number's color, for the wheel's highlight
DIGIT_INK_CENTER = 0.506  # middle of a digit's ink as a share of the line height (Inter Bold, measured)


@dataclass(frozen=True)
class FontSizes:
  current_speed: int = 176
  speed_unit: int = 66
  max_speed: int = 36
  set_speed: int = 112
  personality: int = 72


@dataclass(frozen=True)
class Colors:
  WHITE = rl.WHITE
  WHITE_TRANSLUCENT = rl.Color(255, 255, 255, 200)


FONT_SIZES = FontSizes()
COLORS = Colors()
SHADOW_PAD = 3 * SHADOW_SIGMA
_text_shadows: dict[tuple, np.ndarray] = {}


def _text_shadow(font: rl.Font, text: str, size: int, clip: rl.Rectangle) -> np.ndarray:
  """Blurred alpha of the text at 1x, outside the text. Read back from the screen, which is then restored"""
  rl.cpu.target_raylib()
  screen = rl.cpu.screen()
  k = screen.shape[1] // gui_app.width
  text_size = measure_text_cached(font, text, size)
  w, h = min(int(text_size.x) + 1, gui_app.width), min(int(text_size.y) + 1, gui_app.height)
  region = screen[screen.shape[0] - h * k:, :w * k]
  saved = region.copy()
  region[:] = 0
  rl.begin_scissor_mode(0, 0, w, h)
  rl.draw_text_ex(font, text, rl.Vector2(0, 0), size, 0, rl.WHITE)
  rl.cpu.target_raylib()
  rl.begin_scissor_mode(int(clip.x), int(clip.y), int(clip.width), int(clip.height))
  alpha = np.pad(region[::-1, :, 0].reshape(h, k, w, k).mean(axis=(1, 3)) / 255, SHADOW_PAD)
  region[:] = saved

  ys, xs = (np.arange(n) for n in alpha.shape)
  shadow = np.exp(-np.subtract.outer(ys, ys) ** 2 / (2 * SHADOW_SIGMA ** 2)) @ alpha @ np.exp(-np.subtract.outer(xs, xs) ** 2 / (2 * SHADOW_SIGMA ** 2))
  shadow *= (1 - np.roll(alpha, -SHADOW_OFFSET, axis=0)) / (2 * math.pi * SHADOW_SIGMA ** 2)
  return np.ascontiguousarray(np.rint(255 * shadow), dtype=np.uint8)


def _draw_text(font: rl.Font, text: str, pos: rl.Vector2, size: int, alpha: float, clip: rl.Rectangle) -> None:
  key = (font.texture.id, text, size)
  if key not in _text_shadows:
    _text_shadows[key] = _text_shadow(font, text, size, clip)
  shadow = _text_shadows[key]
  h, w = shadow.shape
  rl.cpu.target_raylib()
  rl.cpu.blit(shadow, w, h, w, True, rl.Rectangle(0, 0, w, h), rl.Rectangle(pos.x - SHADOW_PAD, pos.y - SHADOW_PAD + SHADOW_OFFSET, w, h),
              rl.Vector2(0, 0), 0.0, rl.Color(0, 0, 0, int(255 * SHADOW_ALPHA * alpha)), True)
  rl.draw_text_ex(font, text, pos, size, 0, rl.Color(255, 255, 255, int(255 * 0.9 * alpha)))


class RotatingDigits:
  """VBSM_HUD: a number that turns like the steering wheel icon. raylib_nb binds no rotated text, and drawing into a
  texture in the middle of a frame drops the frame's drawing transform, so the ten digits are drawn once, when the UI
  starts, side by side into one texture. A number is then drawn as its digits' cells, each turned about the number's
  center with rl.draw_texture_pro (the call that turns the wheel). Without the texture the number is plain upright
  text: a failure here must never stop the UI from starting."""

  def __init__(self, font: rl.Font, font_size: int, supersample: int):
    self._font = font
    self._font_size = font_size
    self._supersample = supersample
    self._pad = 2 * supersample  # clear texels around every digit, so no neighbour bleeds in when a cell is turned
    self._cells: list[tuple[int, int, float]] = []  # per digit: x in the texture, cell width, advance
    self._height = 0
    self._ink_center = 0.0
    self._rt: rl.RenderTexture | None = None
    try:
      px = font_size * supersample
      line_height = measure_text_cached(font, "0", px).y
      height = math.ceil(line_height) + 2
      cells, x = [], 0
      for digit in range(10):
        advance = measure_text_cached(font, str(digit), px).x
        width = math.ceil(advance) + 2 * self._pad
        cells.append((x, width, advance))
        x += width
      rt = rl.load_render_texture(x, height)  # noqa: TID251  (slow on the CPU renderer, but this runs once)
      rl.begin_texture_mode(rt)
      rl.clear_background(rl.Color(255, 255, 255, 0))  # clear white, so a digit's soft edge blends to white, not grey
      for digit, (cell_x, _, _) in enumerate(cells):
        rl.draw_text_ex(font, str(digit), rl.Vector2(cell_x + self._pad, 0), px, 0, rl.WHITE)
      rl.end_texture_mode()
      rl.set_texture_filter(rt.texture, rl.TextureFilter.TEXTURE_FILTER_BILINEAR)
      self._cells, self._height, self._ink_center, self._rt = cells, height, line_height * DIGIT_INK_CENTER, rt
    except Exception:
      cloudlog.exception("VBSM_HUD: no digit texture, the set speed in the wheel's slot will not turn")

  def draw(self, text: str, center_x: float, center_y: float, rotation: float, color: rl.Color, max_width: float) -> None:
    if self._rt is None or not (text.isascii() and text.isdigit()):
      size = measure_text_cached(self._font, text, self._font_size)
      rl.draw_text_ex(self._font, text, rl.Vector2(center_x - size.x / 2, center_y - size.y * DIGIT_INK_CENTER),
                      self._font_size, 0, color)
      return

    cells = [self._cells[int(c)] for c in text]
    total = sum(advance for _, _, advance in cells)
    scale = min(1 / self._supersample, max_width / total)
    x = 0.0
    for cell_x, width, advance in cells:
      # a render texture is stored bottom-up: the negative source height flips it. The origin is the number's
      # center as seen from this cell's top left corner; draw_texture_pro turns the cell about it
      rl.draw_texture_pro(self._rt.texture, rl.Rectangle(cell_x, 0, width, -self._height),
                          rl.Rectangle(center_x, center_y, width * scale, self._height * scale),
                          rl.Vector2((total / 2 - x + self._pad) * scale, self._ink_center * scale), rotation, color)
      x += advance


class HudRenderer(Widget):
  def __init__(self):
    super().__init__()
    """Initialize the HUD renderer."""
    self.is_cruise_set: bool = False
    self.is_cruise_available: bool = True
    self.set_speed: float = SET_SPEED_NA
    self._set_speed_changed_time: float = 0
    self._personality = ''
    self._show_personality = False
    self.speed: float = 0.0
    self.v_ego_cluster_seen: bool = False
    self._engaged: bool = False
    self._cruise_resumable: bool = False
    self._chestnut_fade_time: float = 0

    self._can_draw_top_icons = True
    self._show_wheel_critical = False

    self._font_bold: rl.Font = gui_app.font(FontWeight.BOLD)
    self._font_medium: rl.Font = gui_app.font(FontWeight.MEDIUM)
    self._font_semi_bold: rl.Font = gui_app.font(FontWeight.SEMI_BOLD)
    self._font_display: rl.Font = gui_app.font(FontWeight.DISPLAY)

    self._torque_bar = TorqueBar()

    self._txt_wheel: rl.Texture = gui_app.texture('icons_mici/wheel.png', WHEEL_SIZE, WHEEL_SIZE)
    self._txt_wheel_highlight = glow_highlight_texture('icons_mici/wheel.png', WHEEL_SIZE)
    self._txt_chestnut: rl.Texture = gui_app.texture('icons_mici/chestnut.png', 48, 36)
    self._txt_chestnut_green: rl.Texture = gui_app.texture('icons_mici/chestnut_green.png', 48, 36)
    self._txt_chestnut_orange: rl.Texture = gui_app.texture('icons_mici/chestnut_orange.png', 61, 36)
    self._chestnut_icon: rl.Texture | None = None
    self._chestnut_shown: rl.Texture | None = None  # VBSM_HUD: the icon being drawn, kept while it fades out
    self._status = StatusFade(0.1)
    self._wheel_critical_filter = FirstOrderFilter(0, 0.1, 1 / gui_app.target_fps)
    self._wheel_angle_filter = FirstOrderFilter(0, 0.1, 1 / gui_app.target_fps)

    self._set_speed_alpha_filter = FirstOrderFilter(0.0, 0.1, 1 / gui_app.target_fps)
    self._set_speed_alpha = 0.0
    self._personality_alpha_filter = FirstOrderFilter(0.0, 0.1, 1 / gui_app.target_fps)
    self._chestnut_alpha_filter = FirstOrderFilter(0.0, 0.1, 1 / gui_app.target_fps)

    # VBSM_HUD: the set speed in the steering wheel's slot. 0 = the wheel is drawn, 1 = the number
    self._wheel_digits = RotatingDigits(self._font_display, WHEEL_SPEED_FONT_SIZE, WHEEL_SPEED_SUPERSAMPLE)
    self._wheel_speed_mix_filter = FirstOrderFilter(0.0, 0.1, 1 / gui_app.target_fps)
    self._wheel_speed_text = ""

  def set_wheel_critical_icon(self, critical: bool):
    """Set the wheel icon to critical or normal state."""
    self._show_wheel_critical = critical

  def set_torque_bar_hidden(self, hidden: bool):
    self._torque_bar.set_hidden(hidden)

  def set_can_draw_top_icons(self, can_draw_top_icons: bool):
    """Set whether to draw the top part of the HUD."""
    # VBSM_HUD: never. The set speed is drawn in the steering wheel's slot of the side panel (render_steering_wheel),
    # so upstream's set speed at the top left of the camera view stays hidden and nothing has to yield to it
    self._can_draw_top_icons = False

  def drawing_top_icons(self) -> bool:
    # whether we're drawing any top icons currently
    return bool(self._set_speed_alpha > 1e-2)

  def _update_state(self) -> None:
    """Update HUD state based on car state and controls state."""
    sm = ui_state.sm
    personality = str(sm['selfdriveState'].personality) if ui_state.received_since_started("selfdriveState") else ''
    if self._personality and personality != self._personality:
      self._set_speed_changed_time = rl.get_time()
      self._show_personality = True
    self._personality = personality
    if not ui_state.received_since_started("carState"):
      self.is_cruise_set = False
      self._cruise_resumable = False
      self.set_speed = SET_SPEED_NA
      self.speed = 0.0
      return

    car_state = sm['carState']

    set_speed = car_state.vCruiseCluster
    engaged = sm['selfdriveState'].enabled
    if (set_speed != self.set_speed and engaged) or (engaged and not self._engaged):
      self._set_speed_changed_time = rl.get_time()
      self._show_personality = False
    if self._engaged and not engaged:
      self._set_speed_changed_time = 0
    if engaged != self._engaged:
      self._chestnut_fade_time = rl.get_time() if engaged else 0
    # VBSM_HUD: +/- ends an eGPU pop-up so the adjusted set speed shows (CHESTNUT_SET_GRACE)
    if (0 < self.set_speed < SET_SPEED_NA and 0 < set_speed < SET_SPEED_NA and set_speed != self.set_speed and
        rl.get_time() - self._chestnut_fade_time > CHESTNUT_SET_GRACE):
      self._chestnut_fade_time = float('-inf')
    self._engaged = engaged
    self.set_speed = set_speed
    self.is_cruise_set = 0 < self.set_speed < SET_SPEED_NA
    self.is_cruise_available = self.set_speed != -1
    # VBSM_HUD: "resumable" = ACC main still on with a retained set speed.
    # A brake-pedal disengage on Toyota keeps both, so RES brings that number
    # back; a stalk cancel or main-off drops the retained speed and the
    # cluster reports none.
    self._cruise_resumable = bool(car_state.cruiseState.available) and self.is_cruise_set

    v_ego_cluster = car_state.vEgoCluster
    self.v_ego_cluster_seen = self.v_ego_cluster_seen or v_ego_cluster != 0.0
    v_ego = v_ego_cluster if self.v_ego_cluster_seen else car_state.vEgo
    speed_conversion = CV.MS_TO_KPH if ui_state.is_metric else CV.MS_TO_MPH
    self.speed = max(0.0, v_ego * speed_conversion)

  def _render(self, rect: rl.Rectangle) -> None:
    """Render HUD elements to the screen."""

    self._torque_bar.render(rect)

    if self.is_cruise_set:
      self._draw_set_speed(rect)

  def render_steering_wheel(self, rect: rl.Rectangle) -> None:
    """Draw the steering wheel centered at the bottom of rect, after render() has updated state."""
    self._update_wheel_speed()  # VBSM_HUD
    self._update_model_source()  # VBSM_HUD: the eGPU pop-up shares the slot
    self._draw_steering_wheel(rect)
    self._draw_wheel_speed(rect)  # VBSM_HUD
    self._draw_model_source(rect)  # VBSM_HUD

  def _update_wheel_speed(self) -> None:
    """VBSM_HUD: the wheel's slot shows the set speed while there is one, the wheel otherwise. "There is one" = the
    car is on and the cluster reports a set speed that is in use (engaged) or that RES would bring back (ACC main
    on with a retained speed; a brake-pedal disengage on Toyota keeps it). The road view draws this slot offroad
    too, without render(), so the state from the last drive must not count there."""
    show = (ui_state.started and self.is_cruise_set and
            (self._engaged or self._cruise_resumable or 0 < rl.get_time() - self._set_speed_changed_time < SET_SPEED_PERSISTENCE))
    if show:  # the last number stays while it fades back to the wheel
      self._wheel_speed_text = str(round(self.set_speed if ui_state.is_metric else self.set_speed * KM_TO_MILE))
    self._wheel_speed_mix_filter.update(show)

  def _draw_wheel_speed(self, rect: rl.Rectangle) -> None:
    """VBSM_HUD: the set speed where the wheel is, drawn as the wheel is: same center, same turn with the steering
    angle, white and dimmed while disengaged, green while engaged, orange on a critical alert."""
    mix = self._wheel_speed_mix_filter.x
    if mix < 1e-2 or not self._wheel_speed_text:
      return

    engaged = self._status.weight(UIStatus.ENGAGED) + self._status.weight(UIStatus.LAT_ONLY)
    critical = self._wheel_critical_filter.x * engaged
    status_color = self._status.color({UIStatus.ENGAGED: WHEEL_GREEN, UIStatus.OVERRIDE: WHEEL_WHITE, UIStatus.DISENGAGED: WHEEL_WHITE})
    # the wheel's white highlight, as a share of white in the color: a second pass over the digits would double the cost
    color = lerp_color(lerp_color(status_color, WHEEL_ORANGE, critical), WHEEL_WHITE, WHEEL_SPEED_GLOW * engaged)
    pos_x = int(rect.x + rect.width / 2)
    pos_y = int(rect.y + rect.height - 10 - WHEEL_SIZE / 2)
    rotation = -ui_state.sm['carState'].steeringAngleDeg * self._wheel_angle_filter.x
    alpha = 255 * (1 - (1 - DIMMED_ICON_ALPHA) * self._status.weight(UIStatus.DISENGAGED)) * mix
    alpha *= 1 - self._chestnut_alpha_filter.x  # VBSM_HUD: the eGPU pop-up takes the slot
    if alpha < 1:
      return

    self._wheel_digits.draw(self._wheel_speed_text, pos_x, pos_y, rotation, rl.Color(color.r, color.g, color.b, int(alpha)),
                            WHEEL_SPEED_MAX_WIDTH)

  def _update_model_source(self) -> None:
    """VBSM_HUD: the eGPU state pops up in the side panel's set-speed slot for CHESTNUT_PERSISTENCE after it changes
    and on engage, in place of the set speed or the wheel, then fades and gives the slot back. Loading pulses for the
    same time, not for the whole load (the set speed would be hidden that long); ready or failed pops up again when
    the load ends. The road view draws the slot offroad too: no icon there."""
    icon = None
    if ui_state.started:
      if ui_state.chestnut_state == ChestnutState.LOADING:
        icon = self._txt_chestnut
      elif ui_state.chestnut_state in (ChestnutState.UNCOMPILED, ChestnutState.FAILED):
        icon = self._txt_chestnut_orange
      elif ui_state.chestnut_state == ChestnutState.ACTIVE:
        icon = self._txt_chestnut_green
    if icon is not self._chestnut_icon:
      self._chestnut_icon = icon
      if icon is not None:
        self._chestnut_fade_time = rl.get_time()
        self._chestnut_shown = icon
    visible = icon is not None and rl.get_time() - self._chestnut_fade_time < CHESTNUT_PERSISTENCE
    self._chestnut_alpha_filter.update(visible)

  def _draw_model_source(self, rect: rl.Rectangle) -> None:
    """VBSM_HUD: the eGPU icon upright at the slot's center (the wheel's and the set speed's center)."""
    alpha = self._chestnut_alpha_filter.x
    icon = self._chestnut_shown
    if alpha < 1e-2 or icon is None:
      return
    opacity = 0.35 + 0.65 * (0.5 - 0.5 * math.cos(rl.get_time() * 6.0)) if icon is self._txt_chestnut else 1.0
    pos = rl.Vector2(int(rect.x + (rect.width - icon.width) / 2), int(rect.y + rect.height - 10 - WHEEL_SIZE / 2 - icon.height / 2))
    rl.draw_texture_ex(icon, pos, 0.0, 1.0, rl.Color(255, 255, 255, int(255 * opacity * alpha)))

  def _draw_steering_wheel(self, rect: rl.Rectangle) -> None:
    engaged = self._status.weight(UIStatus.ENGAGED) + self._status.weight(UIStatus.LAT_ONLY)
    critical = self._wheel_critical_filter.update(self._show_wheel_critical) * engaged
    status_color = self._status.color({UIStatus.ENGAGED: WHEEL_GREEN, UIStatus.OVERRIDE: WHEEL_WHITE, UIStatus.DISENGAGED: WHEEL_WHITE})
    wheel_color = lerp_color(status_color, WHEEL_ORANGE, critical)
    wheel_txt = self._txt_wheel

    # pos
    pos_x = int(rect.x + rect.width / 2)
    pos_y = int(rect.y + rect.height - 10 - wheel_txt.height / 2)
    # ease between the live angle and rest on ignition changes; carState keeps its last angle once stopped
    rotation = -ui_state.sm['carState'].steeringAngleDeg * self._wheel_angle_filter.update(ui_state.started and ui_state.received_since_started('carState'))

    alpha = 255 * (1 - (1 - DIMMED_ICON_ALPHA) * self._status.weight(UIStatus.DISENGAGED))
    alpha *= 1 - self._wheel_speed_mix_filter.x  # VBSM_HUD: the set speed takes the wheel's place
    alpha *= 1 - self._chestnut_alpha_filter.x  # VBSM_HUD: and the eGPU pop-up takes both
    if alpha < 1:  # VBSM_HUD: nothing would show, and on the CPU renderer an invisible draw costs as much as a visible one
      return
    rl.draw_texture_pro(wheel_txt, rl.Rectangle(0, 0, wheel_txt.width, wheel_txt.height),
                        rl.Rectangle(pos_x, pos_y, wheel_txt.width, wheel_txt.height),
                        rl.Vector2(wheel_txt.width / 2, wheel_txt.height / 2), rotation, rl.Color(wheel_color.r, wheel_color.g, wheel_color.b, int(alpha)))
    rl.draw_texture_pro(self._txt_wheel_highlight, rl.Rectangle(0, 0, wheel_txt.width, wheel_txt.height),
                        rl.Rectangle(pos_x, pos_y, wheel_txt.width, wheel_txt.height),
                        rl.Vector2(wheel_txt.width / 2, wheel_txt.height / 2), rotation, rl.Color(255, 255, 255, int(alpha * engaged)))

  def _draw_set_speed(self, rect: rl.Rectangle) -> None:
    """Draw the MAX speed indicator box."""
    visible = 0 < rl.get_time() - self._set_speed_changed_time < SET_SPEED_PERSISTENCE and self._can_draw_top_icons
    engaged = 1 - self._status.weight(UIStatus.DISENGAGED)
    alpha = self._set_speed_alpha_filter.update(visible and not self._show_personality) * engaged
    personality_alpha = self._personality_alpha_filter.update(visible and self._show_personality)
    self._set_speed_alpha = max(alpha, personality_alpha)

    if personality_alpha > 1e-2:
      _draw_text(self._font_bold, tr(self._personality), rl.Vector2(rect.x + 17, rect.y + 6), FONT_SIZES.personality, personality_alpha, rect)
      _draw_text(self._font_semi_bold, tr("driving personality"), rl.Vector2(rect.x + 17, rect.y + 88), FONT_SIZES.max_speed, personality_alpha, rect)
    if alpha < 1e-2:
      return

    x = rect.x
    y = rect.y

    set_speed = self.set_speed
    if self.is_cruise_set and not ui_state.is_metric:
      set_speed *= KM_TO_MILE

    set_speed_text = CRUISE_DISABLED_CHAR if not self.is_cruise_set else str(round(set_speed))
    _draw_text(self._font_display, set_speed_text, rl.Vector2(x + 13 + 4, y + 3 - 8 - 3 + 4), FONT_SIZES.set_speed, alpha, rect)
    _draw_text(self._font_semi_bold, tr("MAX"), rl.Vector2(x + 25, y + FONT_SIZES.set_speed - 7 + 4), FONT_SIZES.max_speed, alpha, rect)

  def _draw_current_speed(self, rect: rl.Rectangle) -> None:
    """Draw the current vehicle speed and unit."""
    speed_text = str(round(self.speed))
    speed_text_size = measure_text_cached(self._font_bold, speed_text, FONT_SIZES.current_speed)
    speed_pos = rl.Vector2(rect.x + rect.width / 2 - speed_text_size.x / 2, 180 - speed_text_size.y / 2)
    rl.draw_text_ex(self._font_bold, speed_text, speed_pos, FONT_SIZES.current_speed, 0, COLORS.WHITE)

    unit_text = tr("km/h") if ui_state.is_metric else tr("mph")
    unit_text_size = measure_text_cached(self._font_medium, unit_text, FONT_SIZES.speed_unit)
    unit_pos = rl.Vector2(rect.x + rect.width / 2 - unit_text_size.x / 2, 290 - unit_text_size.y / 2)
    rl.draw_text_ex(self._font_medium, unit_text, unit_pos, FONT_SIZES.speed_unit, 0, COLORS.WHITE_TRANSLUCENT)

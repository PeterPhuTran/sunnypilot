import math
import raylib_nb as rl
from dataclasses import dataclass
from openpilot.common.constants import CV
from openpilot.selfdrive.ui.mici.onroad import DIMMED_ICON_ALPHA, glow_highlight_texture
from openpilot.selfdrive.ui.mici.onroad.status import StatusFade, lerp_color
from openpilot.selfdrive.ui.mici.onroad.torque_bar import TorqueBar
from openpilot.selfdrive.ui.ui_state import ui_state, UIStatus, ChestnutState
from openpilot.system.ui.lib.application import gui_app, FontWeight
from openpilot.system.ui.lib.multilang import tr
from openpilot.system.ui.lib.text_measure import measure_text_cached
from openpilot.system.ui.widgets import Widget
from openpilot.common.filter_simple import FirstOrderFilter
from openpilot.cereal import log  # VBSM_HUD: the profile chip's personality names (upstream dropped the import)


# Constants
SET_SPEED_NA = 255
KM_TO_MILE = 0.621371
CRUISE_DISABLED_CHAR = '–'

SET_SPEED_PERSISTENCE = 2.5  # seconds
# VBSM_HUD: how long the chestnut status icon lingers after a state change, so the state is readable
CHESTNUT_PERSISTENCE = 6.0  # seconds
# VBSM_HUD: the confidence ball's track along the right edge of the camera view (margin + diameter)
CONFIDENCE_BALL_COLUMN = 10 + 2 * 16
WHEEL_SIZE = 52
WHEEL_WHITE = rl.Color(255, 255, 255, 255)
WHEEL_GREEN = rl.Color(0, 255, 64, 255)
WHEEL_ORANGE = rl.Color(255, 115, 0, 255)


@dataclass(frozen=True)
class FontSizes:
  current_speed: int = 176
  speed_unit: int = 66
  max_speed: int = 36
  set_speed: int = 112


@dataclass(frozen=True)
class Colors:
  WHITE = rl.WHITE
  WHITE_TRANSLUCENT = rl.Color(255, 255, 255, 200)


FONT_SIZES = FontSizes()
COLORS = Colors()


class HudRenderer(Widget):
  def __init__(self):
    super().__init__()
    """Initialize the HUD renderer."""
    self.is_cruise_set: bool = False
    self.is_cruise_available: bool = True
    self.set_speed: float = SET_SPEED_NA
    self._set_speed_changed_time: float = 0
    # VBSM_HUD: always-visible driving profile chip (tap target owned by the
    # parent view); personality comes LIVE from selfdriveState, not a param
    # poll, so wheel-button cycling and settings changes reflect instantly
    self.profile_chip_rect = rl.Rectangle(0, 0, 0, 0)
    self._profile_names = {v: k[:3].upper() for k, v in log.LongitudinalPersonality.schema.enumerants.items()}
    self._personality: int = -1
    self._profile_flash = FirstOrderFilter(0.0, 0.3, 1 / gui_app.target_fps)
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
    self._status = StatusFade(0.1)
    self._wheel_critical_filter = FirstOrderFilter(0, 0.1, 1 / gui_app.target_fps)
    self._wheel_angle_filter = FirstOrderFilter(0, 0.1, 1 / gui_app.target_fps)

    self._set_speed_alpha_filter = FirstOrderFilter(0.0, 0.1, 1 / gui_app.target_fps)
    self._set_speed_alpha = 0.0
    self._chestnut_alpha_filter = FirstOrderFilter(0.0, 0.1, 1 / gui_app.target_fps)

  def set_wheel_critical_icon(self, critical: bool):
    """Set the wheel icon to critical or normal state."""
    self._show_wheel_critical = critical

  def set_torque_bar_hidden(self, hidden: bool):
    self._torque_bar.set_hidden(hidden)

  def set_can_draw_top_icons(self, can_draw_top_icons: bool):
    """Set whether to draw the top part of the HUD."""
    self._can_draw_top_icons = can_draw_top_icons

  def drawing_top_icons(self) -> bool:
    # whether we're drawing any top icons currently
    return bool(self._set_speed_alpha > 1e-2)

  def _update_state(self) -> None:
    """Update HUD state based on car state and controls state."""
    sm = ui_state.sm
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
    if engaged != self._engaged:
      self._chestnut_fade_time = rl.get_time() if engaged else 0
    self._engaged = engaged
    # VBSM_HUD: live personality for the profile chip
    pers = int(sm['selfdriveState'].personality.raw)
    if pers != self._personality:
      if self._personality >= 0:
        self._profile_flash.x = 1.0
      self._personality = pers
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

    self._draw_profile_chip(rect)

    self._draw_model_source(rect)

  def render_steering_wheel(self, rect: rl.Rectangle) -> None:
    """Draw the steering wheel centered at the bottom of rect, after render() has updated state."""
    self._draw_steering_wheel(rect)

  def _draw_model_source(self, rect: rl.Rectangle) -> None:
    loading = ui_state.chestnut_state == ChestnutState.LOADING
    if loading:
      icon = self._txt_chestnut
      opacity = 0.35 + 0.65 * (0.5 - 0.5 * math.cos(rl.get_time() * 6.0))
    elif ui_state.chestnut_state in (ChestnutState.UNCOMPILED, ChestnutState.FAILED):
      icon = self._txt_chestnut_orange
      opacity = 1.0
    elif ui_state.chestnut_state == ChestnutState.ACTIVE:
      icon = self._txt_chestnut_green
      opacity = 1.0
    else:
      return

    if icon is not self._chestnut_icon:
      self._chestnut_fade_time = rl.get_time()
      self._chestnut_icon = icon
    # VBSM_HUD: linger longer than the set-speed fade so the state is readable
    visible = loading or rl.get_time() - self._chestnut_fade_time < CHESTNUT_PERSISTENCE
    alpha = self._chestnut_alpha_filter.update(visible)
    if alpha < 1e-2:
      return

    pos = rl.Vector2(rect.x + 14, rect.y + rect.height - 10 - icon.height)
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
    rl.draw_texture_pro(wheel_txt, rl.Rectangle(0, 0, wheel_txt.width, wheel_txt.height),
                        rl.Rectangle(pos_x, pos_y, wheel_txt.width, wheel_txt.height),
                        rl.Vector2(wheel_txt.width / 2, wheel_txt.height / 2), rotation, rl.Color(wheel_color.r, wheel_color.g, wheel_color.b, int(alpha)))
    rl.draw_texture_pro(self._txt_wheel_highlight, rl.Rectangle(0, 0, wheel_txt.width, wheel_txt.height),
                        rl.Rectangle(pos_x, pos_y, wheel_txt.width, wheel_txt.height),
                        rl.Vector2(wheel_txt.width / 2, wheel_txt.height / 2), rotation, rl.Color(255, 255, 255, int(alpha * engaged)))

  def _draw_set_speed(self, rect: rl.Rectangle) -> None:
    """Draw the MAX speed indicator box."""
    # VBSM_HUD: the set speed used to fade 2.5s after a change, leaving the
    # driver blind to it for most of the drive; keep it up whenever engaged
    # AND whenever cruise can be resumed (main on, set speed retained), so the
    # driver sees what RES will bring back. Cancelled/unavailable cruise keeps
    # the old change-triggered fade. Upstream's fade-out while disengaged is not
    # applied: a resumable speed is shown disengaged on purpose.
    alpha = self._set_speed_alpha = self._set_speed_alpha_filter.update(
      self._can_draw_top_icons and (self._engaged or self._cruise_resumable or
                                    0 < rl.get_time() - self._set_speed_changed_time < SET_SPEED_PERSISTENCE))
    if alpha < 1e-2:
      return

    x = rect.x
    y = rect.y

    set_speed_color = rl.Color(255, 255, 255, int(255 * 0.9 * alpha))

    set_speed = self.set_speed
    if self.is_cruise_set and not ui_state.is_metric:
      set_speed *= KM_TO_MILE

    # VBSM_HUD: bare number, no MAX label, no shadow circle -- tucked into the
    # top-left corner at half size; the black outline carries legibility on
    # its own over bright road scenes
    set_speed_text = CRUISE_DISABLED_CHAR if not self.is_cruise_set else str(round(set_speed))
    size = FONT_SIZES.set_speed / 2
    tx = x + 10
    ty = y + 8
    outline = rl.Color(0, 0, 0, int(255 * 0.9 * alpha))
    for ox, oy in ((-2, 0), (2, 0), (0, -2), (0, 2), (-2, -2), (2, -2), (-2, 2), (2, 2)):
      rl.draw_text_ex(self._font_display, set_speed_text, rl.Vector2(tx + ox, ty + oy), size, 0, outline)
    rl.draw_text_ex(self._font_display, set_speed_text, rl.Vector2(tx, ty), size, 0, set_speed_color)

  def _draw_profile_chip(self, rect: rl.Rectangle) -> None:
    # VBSM_HUD: top-right of the camera view, left of the confidence ball's column
    # alerts own the screen: the same yield the set-speed number uses
    # (augmented_road_view clears can_draw_top_icons while an alert renders)
    if self._personality < 0 or not self._can_draw_top_icons:
      self.profile_chip_rect = rl.Rectangle(0, 0, 0, 0)  # a hidden chip is no tap target
      return
    # gap-distance bars, factory-cruise idiom: 1 blue bar = aggressive (tight),
    # 2 = standard, 3 = relaxed (long). Enum is aggressive=0/standard=1/relaxed=2,
    # so filled = personality + 1. Unfilled slots stay faint so the scale reads.
    filled = self._personality + 1
    # slimmed per user preference. The set-speed number owns top-left, the eGPU icon
    # bottom-left, and since 2026-11-29 the confidence ball runs up and down the right
    # edge (10 px margin + 32 px ball), so the chip sits left of that column
    w, h = 78, 40
    x = rect.x + rect.width - CONFIDENCE_BALL_COLUMN - 10 - w
    y = rect.y + 14
    self.profile_chip_rect = rl.Rectangle(x, y, w, h)
    flash = self._profile_flash.update(0.0)
    bg = rl.Color(255, 255, 255, int(255 * (0.14 + 0.45 * flash)))
    rl.draw_rectangle_rounded(self.profile_chip_rect, 0.5, 8, bg)
    bar_w, bar_h, gap = 14, 24, 7
    bx = x + (w - 3 * bar_w - 2 * gap) / 2
    by = y + (h - bar_h) / 2
    for i in range(3):
      r = rl.Rectangle(bx + i * (bar_w + gap), by, bar_w, bar_h)
      if i < filled:
        rl.draw_rectangle_rounded(r, 0.35, 6, rl.Color(0, 145, 255, 235))
      else:
        rl.draw_rectangle_rounded(r, 0.35, 6, rl.Color(255, 255, 255, 55))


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

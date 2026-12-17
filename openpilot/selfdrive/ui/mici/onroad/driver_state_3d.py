"""VBSM_DM3D: the comma 3's driver-monitoring face in the comma four's side panel (MODS.md s13).

Upstream's comma four draws a 2D "dmoji" there (a person and a turning cone, mici/onroad/driver_state.py). This draws
the comma 3 icon instead: the driver-face picture, a face outline turned in 3D by the driver's head pose, and two arcs
that show where the head points (green while engaged, grey while not, thicker while the head moves). The geometry and
the pose scaling are the comma 3 renderer's own (selfdrive/ui/onroad/driver_state.py, imported, not copied); this
draws them at the dmoji's 60 px instead of the comma 3's 192 px.

It keeps the dmoji's interface, so the road view lays it out, dims it and hides it under alerts exactly as before,
and it keeps the dmoji's orange during driver-monitoring alerts. The cabin-camera preview and the onboarding training
screen still use the dmoji."""
import numpy as np
import raylib_nb as rl
from openpilot.cereal import log
from openpilot.common.filter_simple import FirstOrderFilter
from openpilot.selfdrive.ui.mici.onroad.driver_state import CONE_COLOR_ORANGE
from openpilot.selfdrive.ui.mici.onroad.status import lerp_color
from openpilot.selfdrive.ui.onroad.driver_state import (ARC_ANGLES, ARC_LENGTH, ARC_POINT_COUNT, ARC_THICKNESS_DEFAULT,
                                                        ARC_THICKNESS_EXTEND, BTN_SIZE, DEFAULT_FACE_KPTS_3D, IMG_SIZE,
                                                        SCALES_NEG, SCALES_POS)
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.system.ui.lib.application import gui_app
from openpilot.system.ui.widgets import Widget

AlertSize = log.SelfdriveState.AlertSize

SIZE = 60                    # px: the dmoji's footprint in the side panel
SCALE = SIZE / BTN_SIZE      # the comma 3 icon is 192 px
ARC_LEN = ARC_LENGTH * SCALE
OUTLINE_THICKNESS = 2.0      # px: the comma 3's 5.2 px scaled down (1.6) is too thin to read at this size
ARC_MIN_THICKNESS = 2.0
ARC_ALPHA = 0.4              # the comma 3's arc opacity
OPACITY_ACTIVE = 0.65        # the comma 3's face opacity while the camera policy is monitoring
OPACITY_INACTIVE = 0.2       # ...and while it is not (the face also flattens, as on the comma 3)
FLAT_INACTIVE = 0.5          # the comma 3's dm_fade_state target when not monitoring

WHITE = rl.Color(255, 255, 255, 255)
ARC_GREEN = rl.Color(26, 242, 66, 255)    # comma 3 engaged
ARC_GREY = rl.Color(139, 139, 139, 255)   # comma 3 disengaged
ORANGE = rl.Color(*CONE_COLOR_ORANGE, 255)


class DriverState3DRenderer(Widget):
  BASE_SIZE = SIZE

  def __init__(self, background: bool = True):
    super().__init__()
    self._background = background
    self.set_rect(rl.Rectangle(0, 0, SIZE, SIZE))

    self._is_active = False
    self._is_rhd = False
    self._should_draw = False
    self._dimmed = 0.0
    self._show_under_alerts = False
    self._force_active = False
    self._warning = False

    dt = 1 / gui_app.target_fps
    self._show_filter = FirstOrderFilter(0.0, 0.1, dt)
    self._flat_filter = FirstOrderFilter(FLAT_INACTIVE, 0.25, dt)  # the comma 3 eased 0.2 per 20 Hz frame
    self._warning_filter = FirstOrderFilter(0.0, 0.1, dt)
    self._pose = np.zeros(3, dtype=np.float32)       # the comma 3's driver_pose_vals (scaled, smoothed)
    self._pose_diff = np.zeros(3, dtype=np.float32)  # the comma 3's driver_pose_diff: how fast the head moves

    img = round(IMG_SIZE * SCALE)
    self._face_img = gui_app.texture("icons/driver_face.png", img, img)
    self._face_lines = [rl.Vector2(0, 0) for _ in range(len(DEFAULT_FACE_KPTS_3D))]
    self._h_arc = [rl.Vector2(0, 0) for _ in range(ARC_POINT_COUNT)]
    self._v_arc = [rl.Vector2(0, 0) for _ in range(ARC_POINT_COUNT)]

  # the dmoji's interface (mici/onroad/driver_state.py), as the road view drives it
  def set_should_draw(self, should_draw: bool):
    self._should_draw = should_draw

  def set_dimmed(self, dimmed: float):
    self._dimmed = dimmed

  def set_warning(self, warning: bool):
    self._warning = warning

  def set_show_under_alerts(self, show_under_alerts: bool):
    self._show_under_alerts = show_under_alerts

  def set_force_active(self, force_active: bool):
    self._force_active = force_active

  @property
  def should_draw(self) -> bool:
    # dimmed needs no driver data, so it also shows offroad (as the dmoji does)
    return (self._should_draw and (self._show_under_alerts or ui_state.sm["selfdriveState"].alertSize == AlertSize.none) and
            (self._dimmed > 0 or ui_state.received_since_started("driverStateV2")))

  @property
  def effective_active(self) -> bool:
    return bool(self._force_active or self._is_active)

  @property
  def is_rhd(self) -> bool:
    return self._is_rhd

  def _update_state(self):
    sm = ui_state.sm
    dm_state = sm["driverMonitoringState"]
    self._is_active = sm.valid["driverMonitoringState"] and dm_state.activePolicy == log.DriverMonitoringState.MonitoringPolicy.vision
    self._is_rhd = dm_state.isRHD

    self._show_filter.update(1.0 if self.should_draw else 0.0)
    self._flat_filter.update(0.0 if self.effective_active else FLAT_INACTIVE)
    self._warning_filter.update(1.0 if self._warning else 0.0)

    # the comma 3's pose update, once per driver-monitoring model frame (20 Hz), not per UI frame
    if ui_state.started and sm.updated["driverStateV2"]:
      driverstate = sm["driverStateV2"]
      data = driverstate.rightDriverData if self._is_rhd else driverstate.leftDriverData
      orient = np.array(data.faceOrientation, dtype=np.float32)
      if orient.shape == (3,) and np.all(np.isfinite(orient)):
        v = orient * np.where(orient < 0, SCALES_NEG, SCALES_POS)
        self._pose_diff = np.abs(self._pose - v)
        self._pose = 0.8 * v + 0.2 * self._pose

  def _render(self, rect: rl.Rectangle):
    show = self._show_filter.x
    if show < 1e-2:
      return  # on the software renderer an invisible draw costs as much as a visible one
    cx, cy = rect.x + rect.width / 2, rect.y + rect.height / 2
    flat = self._flat_filter.x
    warning = self._warning_filter.x

    # the comma 3's face model, turned by the head pose (flattened while not monitoring)
    sins = np.sin(self._pose * (1.0 - flat))
    coss = np.cos(self._pose * (1.0 - flat))
    sin_y, sin_x, sin_z = sins
    cos_y, cos_x, cos_z = coss
    r_xyz = np.array([
      [cos_x * cos_z, cos_x * sin_z, -sin_x],
      [-sin_y * sin_x * cos_z - cos_y * sin_z, -sin_y * sin_x * sin_z + cos_y * cos_z, -sin_y * cos_x],
      [cos_y * sin_x * cos_z - sin_y * sin_z, cos_y * sin_x * sin_z + sin_y * cos_z, cos_y * cos_x],
    ])
    kpts = DEFAULT_FACE_KPTS_3D @ r_xyz.T
    kpts[:, 2] = kpts[:, 2] * (1.0 - flat) + 8 * flat
    depth = (kpts[:, 2] - 8) / 120.0 + 1.0
    pts = kpts[:, :2] * depth[:, None] * SCALE
    for p, (x, y) in zip(self._face_lines, pts, strict=True):
      p.x, p.y = float(cx + x), float(cy + y)

    # dimmed (offroad, or disengaged without always-on DM) looks like not monitoring, as the dmoji does
    opacity = OPACITY_ACTIVE if self.effective_active else OPACITY_INACTIVE
    opacity = (opacity + (OPACITY_INACTIVE - opacity) * self._dimmed) * show
    ink = lerp_color(WHITE, ORANGE, warning)

    if self._background:
      rl.draw_circle(int(cx), int(cy), SIZE / 2, rl.Color(0, 0, 0, int(70 * show)))
    img_pos = rl.Vector2(cx - self._face_img.width / 2, cy - self._face_img.height / 2)
    rl.draw_texture_v(self._face_img, img_pos, rl.Color(ink.r, ink.g, ink.b, int(255 * opacity)))
    rl.draw_spline_linear(self._face_lines, len(self._face_lines), OUTLINE_THICKNESS,
                          rl.Color(ink.r, ink.g, ink.b, int(255 * opacity)))

    # the comma 3's arcs: where the head points, thicker while it moves
    arc = lerp_color(lerp_color(ARC_GREEN, ARC_GREY, min(1.0, self._dimmed)), ORANGE, warning)
    arc_alpha = int(255 * ARC_ALPHA * (1.0 - flat) * show)
    if arc_alpha < 1:
      return
    arc_color = rl.Color(arc.r, arc.g, arc.b, arc_alpha)
    h_thick = self._arc(self._h_arc, -sins[1] * ARC_LEN / 2, cx, cy - ARC_LEN / 2, sins[1], self._pose_diff[1], True)
    v_thick = self._arc(self._v_arc, -sins[0] * ARC_LEN / 2, cx - ARC_LEN / 2, cy, sins[0], self._pose_diff[0], False)
    if h_thick:
      rl.draw_spline_linear(self._h_arc, ARC_POINT_COUNT, h_thick, arc_color)
    if v_thick:
      rl.draw_spline_linear(self._v_arc, ARC_POINT_COUNT, v_thick, arc_color)

  @staticmethod
  def _arc(points: list, delta: float, x: float, y: float, sin_val: float, diff_val: float, horizontal: bool) -> float:
    """The comma 3's _calculate_arc_data at this size: fill points with a half ellipse, return its thickness (0 = none)."""
    size = abs(delta)
    if size <= 0:
      return 0.0
    thickness = max(ARC_MIN_THICKNESS, (ARC_THICKNESS_DEFAULT + ARC_THICKNESS_EXTEND * min(1.0, diff_val * 5.0)) * SCALE)
    start = (90 if sin_val > 0 else -90) if horizontal else (0 if sin_val > 0 else 180)
    if horizontal:
      x, w, h = min(x + delta, x), size, ARC_LEN
    else:
      y, w, h = min(y + delta, y), ARC_LEN, size
    angles = ARC_ANGLES + np.deg2rad(start)
    xs = x + w / 2 + np.cos(angles) * w / 2
    ys = y + h / 2 - np.sin(angles) * h / 2
    for p, px, py in zip(points, xs, ys, strict=True):
      p.x, p.y = float(px), float(py)
    return float(thickness)

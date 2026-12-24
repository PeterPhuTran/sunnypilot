"""VBSM_DMDOT: the driver-monitoring icon as a white circle and a green dot (MODS.md s13).

Upstream's comma four draws a 2D "dmoji" in the side panel (a person and a turning cone, mici/onroad/driver_state.py).
This draws a circle with a dot that shows where the driver faces: left, right, up and down as the driver sees them, in
the middle for straight ahead, and on the circle from the angle where openpilot counts the head as turned away.

The angles are driver monitoring's own (driverMonitoringState's pose, less the forward direction it learns for this
driver), so the dot shows what the policy sees. Nothing here feeds back into driver monitoring.

It keeps the dmoji's interface, so the road view lays it out, dims it and hides it under alerts exactly as before, and
the dmoji's orange during driver-monitoring alerts. The cabin-camera preview and the onboarding training screen still
use the dmoji."""
import math
import numpy as np
import raylib_nb as rl
from openpilot.cereal import log
from openpilot.common.filter_simple import FirstOrderFilter
from openpilot.selfdrive.monitoring.policy import DRIVER_MONITOR_SETTINGS
from openpilot.selfdrive.ui.mici.onroad.driver_state import CONE_COLOR_GREEN, CONE_COLOR_ORANGE
from openpilot.selfdrive.ui.mici.onroad.status import lerp_color
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.system.ui.lib.application import gui_app
from openpilot.system.ui.widgets import Widget

AlertSize = log.SelfdriveState.AlertSize
MonitoringPolicy = log.DriverMonitoringState.MonitoringPolicy

SIZE = 60            # px: the dmoji's footprint in the side panel
RING_RADIUS = 26.0   # px, to the middle of the line; the dot's center stops here
RING_WIDTH = 3.0
DOT_RADIUS = 7.0
DOT_GAP = 2.0        # px: black edge that keeps the dot apart from the circle

RING_ALPHA = 0.9     # the dmoji's person
DIMMED = 0.35        # the dmoji's fade while not monitoring

WHITE = rl.Color(255, 255, 255, 255)
GREEN = rl.Color(*CONE_COLOR_GREEN, 255)
ORANGE = rl.Color(*CONE_COLOR_ORANGE, 255)

# the policy's limits: the angle that puts the dot on the circle, and the range of the learned forward direction
_S = DRIVER_MONITOR_SETTINGS()
YAW_RIM, PITCH_RIM = _S._POSE_YAW_THRESHOLD_SLACK, _S._POSE_PITCH_THRESHOLD_SLACK  # rad: 28.9 deg, 18.5 deg
YAW_OFFSET = (_S._YAW_MIN_OFFSET, _S._YAW_MAX_OFFSET)
PITCH_OFFSET = (_S._PITCH_MIN_OFFSET, _S._PITCH_MAX_OFFSET)

_T = np.linspace(0.0, 2 * np.pi, 65)
CIRCLE = np.stack([np.cos(_T), np.sin(_T)], axis=1).astype(np.float32)


def draw_smooth_ring(x: float, y: float, inner: float, outer: float, color: rl.Color):
  """A ring (a disc if inner is 0) whose edges fade over 1 px: the CPU renderer draws polygons and circles without
  smoothing, which at this size turns the dot into an octagon that changes shape as it moves"""
  rgb = color.r | color.g << 8 | color.b << 16
  solid, clear = rgb | color.a << 24, rgb
  bands = [(inner + 0.5 if inner > 0 else 0.0, outer - 0.5, solid, solid), (outer - 0.5, outer + 0.5, solid, clear)]
  if inner > 0:
    bands.insert(0, (inner - 0.5, inner + 0.5, clear, solid))
  rl.cpu.target_raylib()
  for r0, r1, c0, c1 in bands:
    pts = np.empty((2 * len(CIRCLE), 2), np.float32)
    pts[0::2] = CIRCLE * r0 + (x, y)
    pts[1::2] = CIRCLE * r1 + (x, y)
    colors = np.empty(len(pts), np.uint32)
    colors[0::2], colors[1::2] = c0, c1
    rl.cpu.triangles(pts, colors, rl.cpu.TRIANGLE_STRIP)


def dot_position(pitch: float, yaw: float, pitch_offset: float, yaw_offset: float, is_rhd: bool) -> tuple[float, float]:
  """Where the dot goes for a head pose (rad): x right and y down as the driver sees them, 1.0 = on the circle.
  driver monitoring's yaw is positive toward the passenger side and its pitch is positive up"""
  x = (yaw - min(max(yaw_offset, YAW_OFFSET[0]), YAW_OFFSET[1])) / YAW_RIM * (-1 if is_rhd else 1)
  y = -(pitch - min(max(pitch_offset, PITCH_OFFSET[0]), PITCH_OFFSET[1])) / PITCH_RIM
  if not (math.isfinite(x) and math.isfinite(y)):
    return 0.0, 0.0
  scale = 1 / max(1.0, math.hypot(x, y))
  return x * scale, y * scale


class DriverStateDotRenderer(Widget):
  BASE_SIZE = SIZE

  def __init__(self):
    super().__init__()
    self.set_rect(rl.Rectangle(0, 0, SIZE, SIZE))
    self._should_draw = False
    self._dimmed = 0.0
    self._show_under_alerts = False
    self._warning = False

    dt = 1 / gui_app.target_fps
    self._show_filter = FirstOrderFilter(0.0, 0.1, dt)
    self._active_filter = FirstOrderFilter(0.0, 0.1, dt)
    self._dot_filter = FirstOrderFilter(0.0, 0.1, dt)
    self._warning_filter = FirstOrderFilter(0.0, 0.1, dt)
    self._x_filter = FirstOrderFilter(0.0, 0.1, dt)
    self._y_filter = FirstOrderFilter(0.0, 0.1, dt)

  # the dmoji's interface (mici/onroad/driver_state.py), as the road view drives it
  def set_should_draw(self, should_draw: bool):
    self._should_draw = should_draw

  def set_dimmed(self, dimmed: float):
    self._dimmed = dimmed

  def set_warning(self, warning: bool):
    self._warning = warning

  def set_show_under_alerts(self, show_under_alerts: bool):
    self._show_under_alerts = show_under_alerts

  @property
  def should_draw(self) -> bool:
    # dimmed needs no driver data, so it also shows offroad (as the dmoji does)
    return (self._should_draw and (self._show_under_alerts or ui_state.sm["selfdriveState"].alertSize == AlertSize.none) and
            (self._dimmed > 0 or ui_state.received_since_started("driverStateV2")))

  def _update_state(self):
    sm = ui_state.sm
    dm_state = sm["driverMonitoringState"]
    vision = dm_state.visionPolicyState
    active = sm.valid["driverMonitoringState"] and dm_state.activePolicy == MonitoringPolicy.vision
    has_pose = ui_state.started and active and vision.faceDetected

    self._show_filter.update(1.0 if self.should_draw else 0.0)
    self._active_filter.update(1.0 if active else 0.0)
    self._warning_filter.update(1.0 if self._warning else 0.0)

    if has_pose:
      pose = vision.pose
      x, y = dot_position(pose.pitch, pose.yaw, pose.pitchCalib.offset, pose.yawCalib.offset, dm_state.isRHD)
      if self._dot_filter.x < 1e-2:  # a face that just came back starts where it is, not where it left
        self._x_filter.x, self._y_filter.x = x, y
      self._x_filter.update(x)
      self._y_filter.update(y)
    self._dot_filter.update(1.0 if has_pose else 0.0)

  def _render(self, rect: rl.Rectangle):
    show = self._show_filter.x
    if show < 1e-2:
      return  # on the software renderer an invisible draw costs as much as a visible one
    cx, cy = rect.x + rect.width / 2, rect.y + rect.height / 2
    warning = self._warning_filter.x

    # dimmed (offroad, or disengaged without always-on DM) looks like not monitoring, as the dmoji does
    lit = self._active_filter.x * (1.0 - self._dimmed)
    alpha = (DIMMED + (1.0 - DIMMED) * lit) * show

    ring = lerp_color(WHITE, ORANGE, warning)
    ring.a = round(255 * RING_ALPHA * alpha)
    draw_smooth_ring(cx, cy, RING_RADIUS - RING_WIDTH / 2, RING_RADIUS + RING_WIDTH / 2, ring)

    dot_alpha = self._dot_filter.x
    if dot_alpha < 1e-2:
      return
    x, y = cx + RING_RADIUS * self._x_filter.x, cy + RING_RADIUS * self._y_filter.x
    dot = lerp_color(lerp_color(WHITE, GREEN, lit), ORANGE, warning)  # green only while it is monitoring
    dot.a = round(255 * alpha * dot_alpha)
    draw_smooth_ring(x, y, 0.0, DOT_RADIUS + DOT_GAP, rl.Color(0, 0, 0, round(255 * show * dot_alpha)))
    draw_smooth_ring(x, y, 0.0, DOT_RADIUS, dot)

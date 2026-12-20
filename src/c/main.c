#include <pebble.h>
#include "ages.h"
#include "art.h"

static Window *window;
static Layer *root;
static AppTimer *timer;
static struct tm now;
static int steps, battery, frame, remaining;
static bool tour, covered;

enum { FPS = 5, EACH = 15, TOUR_LENGTH = EACH * AGE_COUNT };

static void update(Layer *layer, GContext *ctx) {
  int preview = tour ? (TOUR_LENGTH-remaining)/EACH : -1;
  draw_watch(ctx, &now, steps, battery, preview, frame);
}

static void refresh_steps(void) {
  steps = -1;
#ifdef PBL_HEALTH
  time_t end = time(NULL);
  HealthServiceAccessibilityMask mask =
    health_service_metric_accessible(HealthMetricStepCount,time_start_of_today(),end);
  if (mask & HealthServiceAccessibilityMaskAvailable)
    steps = health_service_sum_today(HealthMetricStepCount);
#endif
#ifdef DEBUG_STEPS
  steps = DEBUG_STEPS;
#endif
}

static void next_frame(void *context) {
  timer = NULL;
  ++frame;
  if (--remaining > 0) timer = app_timer_register(1000/FPS,next_frame,NULL);
  else tour = false;
  layer_mark_dirty(root);
}

static void start(bool preview) {
  if (timer) app_timer_cancel(timer);
  timer = NULL;
  tour = preview && !covered;
  remaining = tour ? TOUR_LENGTH : 2*FPS;
  frame = tour ? 0 : (now.tm_hour*60 + now.tm_min)*11;
  if (!covered && (tour || (battery >= 20 && !quiet_time_is_active())))
    timer = app_timer_register(1000/FPS,next_frame,NULL);
  layer_mark_dirty(root);
}

static void minute(struct tm *local, TimeUnits changed) {
  now = *local;
#ifdef DEBUG_HOUR
  now.tm_hour = DEBUG_HOUR;
#endif
  refresh_steps();
  if (!tour) start(false);
  else layer_mark_dirty(root);
}

static void flick(AccelAxisType axis, int32_t direction) {
  if (!covered) start(!tour);
}

static void focus(bool visible) {
  covered = !visible;
  if (visible) {
    time_t t = time(NULL);
    minute(localtime(&t),MINUTE_UNIT);
  } else start(false);
}

static void charge(BatteryChargeState state) {
  battery = state.charge_percent;
  layer_mark_dirty(root);
}

int main(void) {
  window = window_create();
  root = window_get_root_layer(window);
  layer_set_update_proc(root, update);
  window_stack_push(window,true);
  charge(battery_state_service_peek());
  focus(true);
  tick_timer_service_subscribe(MINUTE_UNIT, minute);
  accel_tap_service_subscribe(flick);
  battery_state_service_subscribe(charge);
  app_focus_service_subscribe(focus);
  APP_LOG(APP_LOG_LEVEL_INFO,"Civilization ready, steps=%d heap=%d", steps, (int)heap_bytes_free());
  app_event_loop();
  app_focus_service_unsubscribe();
  battery_state_service_unsubscribe();
  accel_tap_service_unsubscribe();
  tick_timer_service_unsubscribe();
  if (timer) app_timer_cancel(timer);
  window_destroy(window);
}

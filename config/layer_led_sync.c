#define DT_DRV_COMPAT zmk_behavior_synced_brightness

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/led.h>
#include <drivers/behavior.h>
#include <zmk/behavior.h>
#include <zmk/event_manager.h>
#include <zmk/events/activity_state_changed.h>
#include <zmk/events/layer_state_changed.h>
#include <zmk/keymap.h>

static const struct device *const pwm_dev0 = DEVICE_DT_GET(DT_PARENT(DT_NODELABEL(led_main)));
static const struct device *const pwm_dev1 = DEVICE_DT_GET(DT_PARENT(DT_NODELABEL(led_layer0)));

static uint8_t current_brightness = 50;
static bool is_active = true;

static void apply_synced_leds(void) {
    if (!device_is_ready(pwm_dev0) || !device_is_ready(pwm_dev1)) {
        return;
    }

    if (!is_active) {
        led_set_brightness(pwm_dev0, 0, 0);
        led_set_brightness(pwm_dev1, 0, 0);
        led_set_brightness(pwm_dev1, 1, 0);
        led_set_brightness(pwm_dev1, 2, 0);
        return;
    }

    uint8_t layer = zmk_keymap_highest_layer_active();
    led_set_brightness(pwm_dev0, 0, current_brightness);
    led_set_brightness(pwm_dev1, 0, layer == 0 ? current_brightness : 0);
    led_set_brightness(pwm_dev1, 1, layer == 1 ? current_brightness : 0);
    led_set_brightness(pwm_dev1, 2, layer == 2 ? current_brightness : 0);
}

struct synced_brt_config {
    int8_t step;
};

static int on_keymap_binding_pressed(struct zmk_behavior_binding *binding,
                                     struct zmk_behavior_binding_event event) {
    const struct device *dev = zmk_behavior_get_binding(binding->behavior_dev);
    const struct synced_brt_config *cfg = dev->config;

    int next = (int)current_brightness + cfg->step;
    if (next > 100) next = 100;
    if (next < 0) next = 0;
    current_brightness = (uint8_t)next;

    apply_synced_leds();
    return ZMK_BEHAVIOR_OPAQUE;
}

static int on_keymap_binding_released(struct zmk_behavior_binding *binding,
                                      struct zmk_behavior_binding_event event) {
    return ZMK_BEHAVIOR_OPAQUE;
}

static const struct behavior_driver_api synced_brt_driver_api = {
    .binding_pressed = on_keymap_binding_pressed,
    .binding_released = on_keymap_binding_released,
};

#define SYNCED_BRT_INST(n) \
    static const struct synced_brt_config synced_brt_config_##n = { \
        .step = DT_INST_PROP(n, step), \
    }; \
    BEHAVIOR_DT_INST_DEFINE(n, NULL, NULL, NULL, &synced_brt_config_##n, \
                            POST_KERNEL, CONFIG_KERNEL_INIT_PRIORITY_DEFAULT, \
                            &synced_brt_driver_api);

DT_INST_FOREACH_STATUS_OKAY(SYNCED_BRT_INST)

static int led_activity_listener(const zmk_event_t *eh) {
    const struct zmk_activity_state_changed *ev = as_zmk_activity_state_changed(eh);
    if (ev) {
        is_active = (ev->state == ZMK_ACTIVITY_ACTIVE);
        apply_synced_leds();
    }
    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(synced_led_activity, led_activity_listener);
ZMK_SUBSCRIPTION(synced_led_activity, zmk_activity_state_changed);

static int led_layer_listener(const zmk_event_t *eh) {
    apply_synced_leds();
    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(synced_led_layer, led_layer_listener);
ZMK_SUBSCRIPTION(synced_led_layer, zmk_layer_state_changed);

static int synced_led_init(void) {
    apply_synced_leds();
    return 0;
}

SYS_INIT(synced_led_init, APPLICATION, CONFIG_APPLICATION_INIT_PRIORITY);

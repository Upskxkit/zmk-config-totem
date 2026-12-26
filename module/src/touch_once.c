/*
 * SPDX-License-Identifier: MIT
 *
 * The CST816S driver reports a gesture again on every interrupt while the
 * finger stays down. This lets only the first gesture of each touch through.
 */

#define DT_DRV_COMPAT zmk_input_processor_touch_once

#include <zephyr/device.h>
#include <zephyr/kernel.h>
#include <zephyr/input/input.h>
#include <drivers/input_processor.h>

/* A press this long after the last one is a new touch, even if the lift was missed */
#define NEW_TOUCH_MS 1000

struct touch_once_data {
    bool touching;
    bool fired;
    int64_t last_press;
};

static int touch_once_handle_event(const struct device *dev, struct input_event *event,
                                   uint32_t param1, uint32_t param2,
                                   struct zmk_input_processor_state *state) {
    struct touch_once_data *data = dev->data;

    if (event->type == INPUT_EV_KEY && event->code == INPUT_BTN_TOUCH) {
        if (event->value) {
            int64_t now = k_uptime_get();
            if (!data->touching || now - data->last_press > NEW_TOUCH_MS) {
                data->fired = false;
            }
            data->last_press = now;
        }
        /* Keep "fired" on lift: the driver sends the gesture once more after it */
        data->touching = event->value;
    } else if (event->type == INPUT_EV_DEVICE) {
        if (data->fired) {
            return ZMK_INPUT_PROC_STOP;
        }
        data->fired = true;
    }

    return ZMK_INPUT_PROC_CONTINUE;
}

static struct zmk_input_processor_driver_api touch_once_driver_api = {
    .handle_event = touch_once_handle_event,
};

#define TOUCH_ONCE_INST(n)                                                                         \
    static struct touch_once_data touch_once_data_##n;                                             \
    DEVICE_DT_INST_DEFINE(n, NULL, NULL, &touch_once_data_##n, NULL, POST_KERNEL,                  \
                          CONFIG_KERNEL_INIT_PRIORITY_DEFAULT, &touch_once_driver_api);

DT_INST_FOREACH_STATUS_OKAY(TOUCH_ONCE_INST)

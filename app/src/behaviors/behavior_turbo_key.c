/*
 * Copyright (c) 2022 The ZMK Contributors
 * SPDX-License-Identifier: MIT
 */

#include <string.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <drivers/behavior.h>
#include <zmk/behavior.h>
#include <zmk/keymap.h>

LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

struct turbo_config {
    int tap_ms;
    int wait_ms;
    int toggle_term_ms;
    size_t binding_count;
    struct zmk_behavior_binding bindings[];
};

struct turbo_data {
    const struct turbo_config *config;
    struct k_mutex lock;
    struct k_work_delayable work;
    struct zmk_behavior_binding binding;
    struct zmk_behavior_binding_event event;
    int64_t next_press_at;
    bool active;
    bool first_tap_pending;
    bool target_pressed;
};

#define CONTROL_NODE(name) DEVICE_DT_NAME(DT_NODELABEL(turbo_param_##name))

static int resolve_binding(const struct turbo_config *config,
                           const struct zmk_behavior_binding *invocation,
                           struct zmk_behavior_binding *target) {
    *target = config->bindings[config->binding_count - 1];

    for (size_t i = 0; i + 1 < config->binding_count; i++) {
        const char *control = config->bindings[i].behavior_dev;
        if (strcmp(control, CONTROL_NODE(1to1)) == 0) {
            target->param1 = invocation->param1;
        } else if (strcmp(control, CONTROL_NODE(1to2)) == 0) {
            target->param2 = invocation->param1;
        } else if (strcmp(control, CONTROL_NODE(2to1)) == 0) {
            target->param1 = invocation->param2;
        } else if (strcmp(control, CONTROL_NODE(2to2)) == 0) {
            target->param2 = invocation->param2;
        } else {
            return -EINVAL;
        }
    }

    return zmk_behavior_get_binding(target->behavior_dev) ? 0 : -ENODEV;
}

static void turbo_work_handler(struct k_work *work) {
    struct turbo_data *data =
        CONTAINER_OF(k_work_delayable_from_work(work), struct turbo_data, work);
    const struct turbo_config *config = data->config;

    k_mutex_lock(&data->lock, K_FOREVER);

    struct zmk_behavior_binding_event event = data->event;
    event.timestamp = k_uptime_get();

    if (data->target_pressed) {
        data->target_pressed = false;
        int ret = zmk_behavior_invoke_binding(&data->binding, event, false);
        if (ret < 0) {
            data->active = false;
            LOG_ERR("Turbo target release failed: %d", ret);
        }

        if (data->active) {
            int64_t delay = data->next_press_at - k_uptime_get();
            k_work_reschedule(&data->work, delay > 0 ? K_MSEC(delay) : K_NO_WAIT);
        }
    } else if (data->active || data->first_tap_pending) {
        data->first_tap_pending = false;
        int ret = zmk_behavior_invoke_binding(&data->binding, event, true);
        if (ret < 0) {
            data->active = false;
            LOG_ERR("Turbo target press failed: %d", ret);
        } else {
            data->target_pressed = true;
            data->next_press_at = event.timestamp + config->wait_ms;
            k_work_reschedule(&data->work, K_MSEC(config->tap_ms));
        }
    }

    k_mutex_unlock(&data->lock);
}

static int on_turbo_pressed(struct zmk_behavior_binding *binding,
                            struct zmk_behavior_binding_event event) {
    const struct device *dev = zmk_behavior_get_binding(binding->behavior_dev);
    struct turbo_data *data = dev->data;

    k_mutex_lock(&data->lock, K_FOREVER);

    int ret = ZMK_BEHAVIOR_OPAQUE;
    if (data->active) {
        data->active = false;
    } else if (!data->target_pressed && !data->first_tap_pending) {
        ret = resolve_binding(data->config, binding, &data->binding);
        if (!ret) {
            data->event = event;
            data->active = true;
            data->first_tap_pending = true;
            k_work_reschedule(&data->work, K_NO_WAIT);
        }
    }

    k_mutex_unlock(&data->lock);
    return ret;
}

static int on_turbo_released(struct zmk_behavior_binding *binding,
                             struct zmk_behavior_binding_event event) {
    const struct device *dev = zmk_behavior_get_binding(binding->behavior_dev);
    struct turbo_data *data = dev->data;

    k_mutex_lock(&data->lock, K_FOREVER);

    if (data->active && data->event.position == event.position &&
#if IS_ENABLED(CONFIG_ZMK_SPLIT)
        data->event.source == event.source &&
#endif
        event.timestamp - data->event.timestamp > data->config->toggle_term_ms) {
        data->active = false;
    }

    k_mutex_unlock(&data->lock);
    return ZMK_BEHAVIOR_OPAQUE;
}

static int turbo_init(const struct device *dev) {
    struct turbo_data *data = dev->data;
    data->config = dev->config;
    k_mutex_init(&data->lock);
    k_work_init_delayable(&data->work, turbo_work_handler);
    return 0;
}

static const struct behavior_driver_api turbo_driver_api = {
    .binding_pressed = on_turbo_pressed,
    .binding_released = on_turbo_released,
};

#define TURBO_INST(n)                                                                              \
    BUILD_ASSERT(DT_PROP_LEN(n, bindings) > 0, "Turbo requires a target binding");                 \
    BUILD_ASSERT(DT_PROP(n, wait_ms) > 0, "Turbo wait-ms must be positive");                       \
    BUILD_ASSERT(DT_PROP(n, tap_ms) >= 0, "Turbo tap-ms must be nonnegative");                     \
    BUILD_ASSERT(DT_PROP(n, toggle_term_ms) >= -1, "Turbo toggle-term-ms must be at least -1");    \
    static const struct turbo_config turbo_config_##n = {                                          \
        .tap_ms = DT_PROP(n, tap_ms),                                                              \
        .wait_ms = DT_PROP(n, wait_ms),                                                            \
        .toggle_term_ms = DT_PROP(n, toggle_term_ms),                                              \
        .binding_count = DT_PROP_LEN(n, bindings),                                                 \
        .bindings = {LISTIFY(DT_PROP_LEN(n, bindings), ZMK_KEYMAP_EXTRACT_BINDING, (, ), n)},      \
    };                                                                                             \
    static struct turbo_data turbo_data_##n;                                                       \
    BEHAVIOR_DT_DEFINE(n, turbo_init, NULL, &turbo_data_##n, &turbo_config_##n, POST_KERNEL,       \
                       CONFIG_KERNEL_INIT_PRIORITY_DEFAULT, &turbo_driver_api);

DT_FOREACH_STATUS_OKAY(zmk_behavior_turbo_key, TURBO_INST)
DT_FOREACH_STATUS_OKAY(zmk_behavior_turbo_key_one_param, TURBO_INST)
DT_FOREACH_STATUS_OKAY(zmk_behavior_turbo_key_two_param, TURBO_INST)

/*
 * Copyright (c) 2022 The ZMK Contributors
 * SPDX-License-Identifier: MIT
 */

#define DT_DRV_COMPAT zmk_behavior_last_device

#include <drivers/behavior.h>
#include <zmk/behavior.h>
#include <zmk/endpoints.h>

static int on_keymap_binding_pressed(struct zmk_behavior_binding *binding,
                                     struct zmk_behavior_binding_event event) {
    int err = zmk_endpoint_select_previous();
    return err < 0 ? err : ZMK_BEHAVIOR_OPAQUE;
}

static const struct behavior_driver_api behavior_last_device_driver_api = {
    .binding_pressed = on_keymap_binding_pressed,
#if IS_ENABLED(CONFIG_ZMK_BEHAVIOR_METADATA)
    .get_parameter_metadata = zmk_behavior_get_empty_param_metadata,
#endif
};

#define LAST_DEVICE_INST(n)                                                                        \
    BEHAVIOR_DT_INST_DEFINE(n, NULL, NULL, NULL, NULL, POST_KERNEL,                                \
                            CONFIG_KERNEL_INIT_PRIORITY_DEFAULT,                                   \
                            &behavior_last_device_driver_api);

DT_INST_FOREACH_STATUS_OKAY(LAST_DEVICE_INST)

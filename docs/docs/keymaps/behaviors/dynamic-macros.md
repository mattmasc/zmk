---
title: Dynamic Macro Behavior
sidebar_label: Dynamic Macros
---

## Summary

The dynamic macro behavior allows creating macros and replaying them by recording key presses. While recording a macro, you can also play another macro.

:::note
Dynamic macros are cleared on reboot.
:::

:::warning
Each dynamic macro reserves RAM for `CONFIG_ZMK_DYNAMIC_MACRO_MAX_ACTIONS` events (64 by default). A key press and its release each count as one event. Adjust this setting and `CONFIG_ZMK_BEHAVIORS_QUEUE_SIZE` together if you need longer recordings.
:::

## Dynamic Macro Action Defines

Include the action definitions at the top of the keymap file.

```
#include <dt-bindings/zmk/dynamic_macros.h>
```

This will allow you to reference the actions defined in this header such as `PLAY`.

Here is a table describing the action for each define:

| Define   | Action                      |
| -------- | --------------------------- |
| `PLAY`   | Play back a recorded macro  |
| `RECORD` | Toggle recording of a macro |

## Macro Definition

A dynamic macro definition looks like:

```
/ {
    macros {
        dm: dm {
            compatible = "zmk,behavior-dynamic-macro";
            #binding-cells = <1>;
        };
    };
};
```

Add `&dm RECORD` and `&dm PLAY` to your layer's `bindings`. Press the record key to start recording, type the desired keys, then press a binding for `&dm RECORD` again to stop. Press `&dm PLAY` to replay the recording.

## Configuration

### Wait Time

The wait time setting controls how long of a delay is introduced between behaviors. By default, a macro will play back at the speed it
was recorded, but it can be overwritten by assigning a value to the `wait-ms` property of the macro, e.g. `wait-ms = <20>;`.

### No Output

By default, keystrokes will still be sent to the host while a dynamic macro is recording. Setting `no-output` will change this and will not send keystrokes to the host while recording.

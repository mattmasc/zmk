---
title: Adaptive Key
---

An adaptive key picks a binding based on the keycode emitted immediately before it.
The firmware manifest includes [Urob’s Adaptive Key module](https://github.com/urob/zmk-adaptive-key).
For an existing local workspace, run `west update zmk-adaptive-key` before rebuilding.

## Example

Define an adaptive key inside the root node of your keymap.

```dts
/ {
    behaviors {
        adaptive_h: adaptive_h {
            compatible = "zmk,behavior-adaptive-key";
            #binding-cells = <0>;
            bindings = <&kp H>;

            after_a {
                trigger-keys = <A>;
                max-prior-idle-ms = <300>;
                bindings = <&kp U>;
            };
        };
    };
};
```

Use `&adaptive_h` in a layer's `bindings`. Pressing it within 300 ms of A sends U.
Otherwise, it sends H.

Triggers are checked in the order they are defined. A trigger can match several keycodes
and run several bindings in sequence. For modifier matching, timing, and dead keys,
see the [module documentation](https://github.com/urob/zmk-adaptive-key/tree/e987227d625e8863343baf16bd11ff90310482a5#configuration).

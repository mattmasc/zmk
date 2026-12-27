---
title: Turbo Key
---

Turbo Key presses and releases a behavior repeatedly while you hold the key. It
can also keep repeating after a short tap when toggle mode is enabled.

## Example

Define a Turbo Key inside the root node of your keymap.

```dts
/ {
    behaviors {
        turbo_a: turbo_a {
            compatible = "zmk,behavior-turbo-key";
            #binding-cells = <0>;
            bindings = <&kp A>;
            wait-ms = <200>;
            tap-ms = <5>;
        };
    };
};
```

Add `&turbo_a` to a layer's `bindings`. Pressing it sends A immediately, then
repeats while you hold it. Each instance has one active repeat at a time.

## Timing

- `wait-ms` sets the interval between presses. It must be positive and defaults to 200 ms.
- `tap-ms` sets the duration of each press and defaults to 5 ms. If it is longer than
  `wait-ms`, the target is released before the next press begins.
- `toggle-term-ms` defaults to `-1`, which disables toggle mode. Set it to a
  nonnegative duration to keep Turbo running when you release within that time.
  Press the Turbo Key again to stop. If you hold it longer than the threshold,
  releasing stops repetition.

## Mouse clicks

With `CONFIG_ZMK_POINTING=y` and `#include <dt-bindings/zmk/pointing.h>` in your
keymap, a Turbo Key with `bindings = <&mkp LCLK>;` sends repeated left clicks.
For short bursts of movement or scrolling, use `&mmv` or `&msc` and set
`tap-ms` long enough for the pointing behavior to generate input.

## Parameter forwarding

Use `zmk,behavior-turbo-key-one-param` with `#binding-cells = <1>` or
`zmk,behavior-turbo-key-two-param` with `#binding-cells = <2>` to reuse an instance
with different arguments. Put the forwarding controls before one target
binding. For example, `bindings = <&turbo_param_1to1>, <&kp TURBO_PLACEHOLDER>;`
passes the Turbo Key's first parameter to the target's first parameter.
Use `&turbo_param_1to2`, `&turbo_param_2to1`, or `&turbo_param_2to2` for the
other mappings.

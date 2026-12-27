---
title: Tri-state
---

Tri-state invokes one behavior when it starts, another on every press, and a third when it ends.
The firmware manifest includes [Urob’s Tri-state module](https://github.com/urob/zmk-tri-state).
For an existing local workspace, run `west update zmk-tri-state` before rebuilding.

## Alt-Tab Swapper

Define a Swapper inside the root node of your keymap.

```dts
/ {
    behaviors {
        swap: swapper {
            compatible = "zmk,behavior-tri-state";
            #binding-cells = <0>;
            bindings = <&kt LALT>, <&kp TAB>, <&kt LALT>;
            timeout-ms = <1000>;
        };
    };
};
```

Add `&swap` to a layer's `bindings`. The first press holds Left Alt and taps Tab.
Further presses tap Tab while Alt stays held. An unrelated key event releases Alt,
as does the one-second timeout after releasing Swapper.

Use `ignored-key-positions` to keep Swapper active when using another key, such as a reverse switcher bound to `&kp LS(TAB)`.
If Swapper lives on a navigation layer, list that layer in `end-on-layer-deactivation` to release Alt when the layer turns off.

See the [module documentation](https://github.com/urob/zmk-tri-state/tree/c08969627245adeddbcdb6dfc1a4c167c04160e2#configuration) for all interruption options.

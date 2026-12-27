---
title: Leader Key
---

Press a leader key, then type a configured sequence to invoke a behavior.
Sequences match keycodes, so they follow the letters when you change layouts.

The firmware manifest includes [Urob’s Leader Key module](https://github.com/urob/zmk-leader-key).
For an existing local workspace, run `west update zmk-leader-key` before rebuilding.

## Example

Define a leader key inside the root node of your keymap.

```dts
/ {
    behaviors {
        leader: leader {
            compatible = "zmk,behavior-leader-key";
            #binding-cells = <0>;

            escape {
                sequence = <E S C>;
                bindings = <&kp ESC>;
            };
        };
    };
};
```

Add `&leader` to a layer's `bindings`. Press it and type E, S, C to send Escape.
If a key doesn't match a sequence, it cancels the leader and passes through as usual.
Keep sequences distinct so that a complete sequence is never the start of another.

For multiple leader keys, ignored keycodes, and configuration limits, see the
[module documentation](https://github.com/urob/zmk-leader-key/tree/4745294d5f2bc12bbdf91471dd85bfbdbb35c47d#configuration).

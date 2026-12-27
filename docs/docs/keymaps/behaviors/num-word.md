---
title: Numword
---

Numword keeps a number layer active while you type digits and other configured keys.
The firmware manifest includes [Urob’s Auto Layer module](https://github.com/urob/zmk-auto-layer).
For an existing local workspace, run `west update zmk-auto-layer` before rebuilding.

Include the behavior at the top of your keymap.

```c
#include <behaviors/num_word.dtsi>
```

Add `&num_word NUM` to a layer's `bindings`, where `NUM` is the index of your
number layer. Digits, keypad digits, Backspace, Delete, and common arithmetic
symbols keep the layer active. A keycode outside the continuation list ends it.
Press the Numword binding again to exit manually if it is accessible from the number layer.

To keep editing and decimal separators while letting arithmetic operators end Numword, use this override.

```dts
&num_word {
    continue-list = <BSPC DEL DOT COMMA>;
};
```

For custom automatic layers, see the [Auto Layer documentation](https://github.com/urob/zmk-auto-layer/tree/b50d514219c5ad61198f9a8be137c59d0674b11c#configuration).

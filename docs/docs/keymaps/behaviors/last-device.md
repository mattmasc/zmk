---
title: Last Device
---

Last Device returns to the previous distinct host used for keyboard output.
It remembers USB and individual Bluetooth profiles, so repeated presses can
switch between two hosts.

Add `&last_dev` to a layer's `bindings`. The binding takes no parameters.
Use [Bluetooth](bluetooth.md) or [Output Selection](outputs.md) to switch hosts
normally before using Last Device.

The history starts empty at boot. Selecting an output that is disconnected
sets it as preferred, and ZMK can fall back to another available output until
it connects. Disconnecting without another output available does not add a
history entry.

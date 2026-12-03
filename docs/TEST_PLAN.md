# Test Plan

Editor target compilation and a desktop startup smoke run have passed. Gameplay interactions and mobile behavior remain pending.

## Current graybox checks

- [x] Editor target compiles with the installed Unreal 5.8.4 toolchain (MSVC 14.51; caution logged by UBT).
- [x] Editor and standalone Win64 targets compile with the Enhanced Input graybox context.
- [x] Editor game-mode smoke loads `/Game/Maps/L_Graybox` and selects `IFGrayboxGameMode` (confirmed in `Saved/Logs/InfernalFeast.log`).
- [ ] Pawn spawns at arena start; keyboard/mouse and gamepad movement/camera bindings respond.
- [ ] Light and heavy attacks damage the enemy at their intended ranges.
- [ ] Dodge respects cooldown and resolves without floor penetration.
- [ ] Lock-on selects and releases a valid target; camera behavior is readable.
- [ ] Nearby resource can be launched, consumed and cultivated, one choice per object.
- [ ] Restart after defeat restores a valid playable state.

The standalone Win64 target compiles. Directly starting that un-cooked executable produced an async archive assertion before the world load; do not treat the raw executable as a runtime validation. Cook/package it before standalone execution. The Editor game-mode smoke is startup-only; it does not validate the Enhanced Input bindings.

## Vertical slice test areas

Combat: hit windows, interruption, parry/perfect dodge, target switching, boss phases. Elements: all authored combinations, reaction limits, accessibility cues. Resources/save: inventory limits, duplicate reward prevention, interrupted save, migration, suspend/resume. UI: aspect ratio, safe areas, touch sizes, left-hand mode, controller, reduced motion. Performance: high enemy/interactable/VFX counts, memory across repeated runs, sustained frame pacing and thermal test. Release: licenses, package identifiers and signed test build.

## Reporting

Record command, engine/build version, device model/OS, scenario, result and logs. Mark hardware checks pending if no target device is available; never infer physical device performance from desktop runs.

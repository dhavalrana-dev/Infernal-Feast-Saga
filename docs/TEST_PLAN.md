# Test Plan

Editor and Win64 compilation have passed. A pre-HUD Editor startup smoke is diagnostic only; the native touch HUD has compile-only verification, and Android touch behavior defines the gameplay acceptance path.

## Current graybox checks

- [x] Editor target compiles with the installed Unreal 5.8.4 toolchain (MSVC 14.51; caution logged by UBT).
- [x] Editor and standalone Win64 targets compile with the Enhanced Input graybox context.
- [x] Editor and standalone Win64 targets compile with the native UMG landscape touch HUD.
- [x] Pre-HUD Editor game-mode smoke loaded `/Game/Maps/L_Graybox` and selected `IFGrayboxGameMode` (older log entry; not evidence that the new HUD ran).
- [ ] Android package builds with SDK Platform 35, Build Tools 35.0.1, NDK r27c and adb available.
- [ ] On device, movement zone and right-side camera drag work together with multitouch.
- [ ] HUD respects phone/tablet safe areas and landscape aspect ratios; action hit areas are comfortable.
- [ ] On device, light/heavy attacks, dodge, lock-on and sprint respond reliably.
- [ ] On device, Consume/Cast/Cultivate each consume one nearby resource and produce distinct expected outcomes.
- [ ] Light and heavy attacks damage the enemy at their intended ranges.
- [ ] Dodge respects cooldown and resolves without floor penetration.
- [ ] Lock-on selects and releases a valid target; camera behavior is readable.
- [ ] Nearby resource can be launched, consumed and cultivated, one choice per object.
- [ ] Restart after defeat restores a valid playable state.

The standalone Win64 target compiles. Directly starting that un-cooked executable produced an async archive assertion before the world load; do not treat the raw executable as a runtime validation. Cook/package it before standalone execution. The Editor game-mode smoke is startup-only; it does not validate the Enhanced Input bindings.

Android target attempt: `Build.bat InfernalFeast Android Development -project=...` failed SDK validation: `Sdk: not found. Required version r27c.` No Android package or device test was produced.

## Vertical slice test areas

Combat: hit windows, interruption, parry/perfect dodge, target switching, boss phases. Elements: all authored combinations, reaction limits, accessibility cues. Resources/save: inventory limits, duplicate reward prevention, interrupted save, migration, suspend/resume. UI: aspect ratio, safe areas, touch sizes, left-hand mode, controller, reduced motion. Performance: high enemy/interactable/VFX counts, memory across repeated runs, sustained frame pacing and thermal test. Release: licenses, package identifiers and signed test build.

## Reporting

Record command, engine/build version, device model/OS, scenario, result and logs. Mark hardware checks pending if no target device is available; never infer physical device performance from desktop runs.

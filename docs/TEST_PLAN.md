# Test Plan

Editor and Win64 compilation have passed. A pre-HUD Editor startup smoke is diagnostic only; the native touch HUD has compile-only verification, and Android touch behavior defines the gameplay acceptance path.

## Current graybox checks

- [x] Editor target compiles with the installed Unreal 5.8.4 toolchain (MSVC 14.51; caution logged by UBT).
- [x] Editor and standalone Win64 targets compile with the Enhanced Input graybox context.
- [x] Editor and standalone Win64 targets compile with the native UMG landscape touch HUD.
- [x] Pre-HUD Editor game-mode smoke loaded `/Game/Maps/L_Graybox` and selected `IFGrayboxGameMode` (older log entry; not evidence that the new HUD ran).
- [x] Android arm64 target compiles with SDK Platform 36, Build Tools 36.0.0, NDK r28c, Java 21 and adb.
- [x] Full Android cooked package creates `InfernalFeast-arm64.apk` and its OBB; installation succeeds on the Pixel_10_Pro_XL AVD.
- [ ] AVD reaches `/Game/Maps/L_Graybox`: blocked by UE 5.8.4 Vulkan RHI assertion `PSO->VulkanPipeline == 0` during startup. AVD OpenGL ES 3.1 fallback is below UE's supported ES 3.2 minimum. Retest on a supported physical Android device.
- [ ] Physical Android 16 / arm64 install: blocked by device policy (`INSTALL_FAILED_USER_RESTRICTED`, install canceled on device). Enable USB installs/accept the prompt, then retry.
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

Android build and package: `Build.bat InfernalFeast Android Development ...` compiled successfully. `RunUAT.bat BuildCookRun ... -cook -stage -pak -package -archive` produced the arm64 APK and OBB. The AVD installs both, then exits during Vulkan pipeline initialization before loading the map. The exact assertion is in UE 5.8.4 `VulkanPipeline.cpp:2133`. A physical Android 16 / arm64 phone is detected, but its install security policy rejected the APK; runtime comparison is pending.

## Vertical slice test areas

Combat: hit windows, interruption, parry/perfect dodge, target switching, boss phases. Elements: all authored combinations, reaction limits, accessibility cues. Resources/save: inventory limits, duplicate reward prevention, interrupted save, migration, suspend/resume. UI: aspect ratio, safe areas, touch sizes, left-hand mode, controller, reduced motion. Performance: high enemy/interactable/VFX counts, memory across repeated runs, sustained frame pacing and thermal test. Release: licenses, package identifiers and signed test build.

## Reporting

Record command, engine/build version, device model/OS, scenario, result and logs. Mark hardware checks pending if no target device is available; never infer physical device performance from desktop runs.

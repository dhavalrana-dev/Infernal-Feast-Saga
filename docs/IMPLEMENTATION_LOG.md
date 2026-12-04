# Implementation Log

## 2026-12-03 — Project foundation

### Current phase

Phase 0 complete for the local C++ project and documentation foundation; Phase 1 graybox implementation is active. Editor and Win64 Game target compiles pass, and the saved project map loads in Editor game mode. Hands-on interaction validation remains pending.

### Completed

- Audited workspace and available engine/toolchain. Created an independent Unreal 5.8.4 C++ project structure with Mobile Forward baseline.
- Established product, game, technical, art, UI, balance, roadmap, test, provenance and environment documents. Historical GroveQuest docx retained and superseded as source of truth.
- Created first graybox classes for third-person movement/camera, light/heavy attacks, dodge, camera-assisted lock-on, chasing training enemy, throwable elemental resource with a hit callback, three-way resource choice and runtime arena geometry.
- Authored `Content/Maps/L_Graybox.umap` with a PlayerStart using the Editor Python commandlet; set it as the editor and game default map. The GameMode spawns the graybox arena, enemy and resource actors on start.
- Added desktop prototype input mappings and Unreal ignore rules.
- Added configurable Ember/Bloom, Tide/Spark, Tide/Bloom, Ember/Tide and Ember/Spark reaction rules. Reactions currently apply prototype area damage/stun; Root Snare also heals the casting player. This is graybox functionality, with visuals, balancing, and hands-on validation still pending.
- Replaced legacy input bindings with a runtime Enhanced Input context for keyboard/mouse and gamepad, including sprint and all three resource choices. The context is removed when the character ends play.
- Added a native UMG landscape touch HUD with a safe-zone health/progression display, touch-drag movement and camera, and touch buttons for combat, sprint, lock-on and all resource choices. This is the mobile prototype layout; Android visual, multitouch and safe-area checks remain pending.
- Initialized Git and pushed the initial README-only commit to `https://github.com/dhavalrana-dev/Infernal-Feast-Saga.git`.

### Build and tests

- Build: `Build.bat InfernalFeastEditor Win64 Development -project=... -WaitMutex -NoHotReloadFromIDE` — succeeded with UE 5.8.4 and MSVC 14.51. First run exposed target build-setting mismatch and C++ superclass/type errors; fixed, then rebuild passed. MSVC is newer than UE's preferred 14.50 and emitted a caution.
- Build: `Build.bat InfernalFeast Win64 Development -project=... -WaitMutex -NoHotReloadFromIDE` — succeeded; emits the same compiler-version caution.
- Reaction milestone builds: Editor and standalone Win64 targets both compile after adding the config-backed reaction resolver. Headless Editor game startup loaded `/Game/Maps/L_Graybox`, brought the world up with `IFGrayboxGameMode`, and shut down cleanly. This verifies map/GameMode startup only; config values and reaction input sequences still need runtime validation.
- Enhanced Input milestone builds: Editor and standalone Win64 targets compile. Headless Editor game startup still loaded `/Game/Maps/L_Graybox` with `IFGrayboxGameMode`; this confirms startup after the input conversion, not actual key/button response.
- Touch HUD milestone: Editor and standalone Win64 targets compile with UMG. The initial Android attempt preceded discovery of the non-standard SDK path and failed SDK validation; Android compile/package and current emulator runtime results are recorded below.
- Runtime input/combat/resource interactions: pending manual validation.
- Device performance: not measured.

### Assets

The prototype references built-in Unreal BasicShapes. No external asset was acquired. Confirm material tint parameter behavior before treating the graybox palette as verified.

### Blockers

The initial environment audit missed Android SDK/NDK and adb on F:, but that blocker has since been cleared as recorded below. Blender 5.2 is installed, but the local Blender MCP connector and a physical Android target were unavailable. MSVC 14.51 is newer than the engine's preferred compiler; the editor target compiled successfully with it.

### Next milestone

Validate startup on a supported Android device, then check touch movement/camera, action buttons, safe areas, combat, reactions and resource choices.

## 2026-12-03 — Android toolchain, package and emulator smoke

### Completed

- Located the installed Android SDK at `F:/Android/Sdk`, Java 21 at `D:/Java/jdk-21` and NDK r28c at `F:/Android/Sdk/ndk/28.2.13676358`.
- Fixed an Android `-Werror` iterator warning in `IFGrayboxGameMode.cpp`.
- Compiled the Android arm64 target with SDK Platform 36 / Build Tools 36.0.0. Added `Scripts/BuildAndroid.ps1` to set process-local tool paths, compile the Android target, cook, stage, package and archive APK+OBB.
- Built and archived `Artifacts/Android/InfernalFeast-arm64.apk` and `main.1.com.YourCompany.InfernalFeast.obb`. Both install successfully on the Pixel_10_Pro_XL AVD.

### Runtime result

- The first compile-only APK correctly failed because it had no cooked project data. After cooking and packaging the OBB, the descriptor-file error disappeared.
- The packaged app initializes Android and Vulkan, then UE 5.8.4 exits on `Assertion failed: PSO->VulkanPipeline == 0` in `VulkanPipeline.cpp:2133`, before `/Game/Maps/L_Graybox` loads. The AVD reports OpenGL ES 3.1; UE's OpenGL fallback requires ES 3.2 or newer. No touch HUD or combat behavior has been verified.
- A physical Android 16 / arm64 phone (ADB model `23127PN0CG`) was detected. Android rejected the development APK with `INSTALL_FAILED_USER_RESTRICTED` before install, so no package data was changed on that device.
- A project-level attempt to disable the chunked Vulkan PSO cache did not produce a confirmed playable screen and was reverted. The project retains Unreal's default setting.

### Current status

P1.4 Android compile/package is complete. P1.5 remains pending: the AVD has a Vulkan startup failure, and the physical phone requires USB install permission before it can be tested. Mobile gameplay behavior and performance are not yet accepted.

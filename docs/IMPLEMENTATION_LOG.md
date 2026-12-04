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

## 2026-12-04 — P1 combat cooldown recovery

### Completed

- Fixed graybox attack and dodge cooldowns so they count down by frame time and become available again after their configured recovery interval.

### Verification and remaining blockers

- Retried APK installation on the connected Android 16 / arm64 phone. Android returned `INSTALL_FAILED_USER_RESTRICTED` again; the handset must allow USB installs and accept its confirmation prompt.
- Tried to compile the updated Android target. UE's `Build.bat` reported that another invocation is already running and waited for its script lock. Stopped the waiting invocation without interrupting the active process. This code change has not yet been compiled.

## 2026-12-04 — Physical Android install and launch

### Completed

- Installed the APK and transferred the cooked OBB to physical device `23127PN0CG` (Android 16/API 36, arm64-v8a).
- Started `com.epicgames.unreal.GameActivity`. The process remains alive and UE logs a saved Vulkan device pipeline cache, with no Vulkan pipeline assertion in the captured log.

### Remaining visual check

- The phone was dozing with its lock screen active and the notification shade focused over the game. The captured image is black, so it does not establish that `/Game/Maps/L_Graybox` or the HUD rendered. Wake and unlock the handset for the visual and touch checks.
- Retrying the Android compile for the cooldown change again encountered UE's existing `Build.bat` script lock; stopped the waiting invocation without interrupting another process. The change remains uncompiled.

## 2026-12-04 — Android graybox render and HUD pass

### Completed

- Fixed runtime graybox lighting with a movable, shadowless directional light so the arena geometry is visible on the phone.
- Fixed native UMG construction order with a `RebuildWidget` override, and ensured the HUD is created after possession. Fresh physical-device launch now displays the landscape arena, health/progression, eight action buttons and default touch sticks.
- Fixed attack and dodge cooldown timers to recover each frame.
- Rebuilt the full Android arm64 APK+OBB successfully and installed/transferred both to device `23127PN0CG` (Android 16/API 36).

### Verification and remaining tasks

- UE log confirms `/Game/Maps/L_Graybox` loads with `IFGrayboxGameMode`, the mobile HUD is constructed with eight action buttons, and Vulkan initializes on the physical phone.
- An empty-area ADB tap preserves the rendered frame. ADB taps on Light and Cast are followed by a black screenshot with the app process still alive; restarting restores the visible scene. Treat action buttons, movement/look, combat and resource interactions as unverified until this touch/capture anomaly is investigated and input is checked directly on the handset.
- AVD launch remains blocked by the UE 5.8.4 Vulkan pipeline assertion; the supported-device physical launch is now the primary runtime path.

## 2026-12-04 — Android touch input diagnosis

### Completed

- Added low-volume Unreal log messages for HUD touch coordinates and action-button callbacks to make the physical input path observable.
- Confirmed the standard game-and-UI input-mode experiment made the follow-up startup capture dark; reverted it. The final installed build has the prior input mode and a fresh launch renders the arena and HUD.
- Rebuilt the full Android arm64 APK+OBB successfully and installed the updated APK over the existing install. Cooked assets did not change, so the existing OBB remained valid.

### Verification and remaining task

- Fresh physical launch logs the map and HUD construction and shows the arena, HUD and touch sticks.
- ADB-injected button taps have not emitted the new action callback logs. Some follow-up captures are dark, and one attempt showed Android pause/focus events; later attempts kept the game foregrounded. Treat ADB taps as inconclusive and verify with direct handset touch before accepting the input path.

## 2026-12-04 — Documentation aligned with the project briefs

### Completed

- Compared the docs with the master brief, the AAA upgrade brief and the historical GroveQuest document. The AAA brief sets the genre, camera and slice length; the master brief's other requirements still apply.
- Added to the design docs: carried inventory, effect-and-cost preview before choices, recoverable or visibly lost casts, a visible Cultivate payoff, sacrifice examples, temporary transformation in the vertical slice, and HUD feedback rules.
- Added to the technical design: the planned class structure, central balance data, the run state machine, target directory layout, Git LFS rules and the Blender Python workflow.
- Recorded decisions D-007 (palette), D-008 (balance values) and D-009 (directory layout timing).
- Expanded `ASSET_REGISTER.csv` to the master brief's 24 fields and corrected the material entry. Added `PERFORMANCE_REPORT.md` with no measurements yet.
- Added Phase 2 system requirements to the roadmap and recorded device-visibility and replay issues in Known Issues.

### Build and tests

Documentation only. No build or test was run.

## 2026-12-04 — Developer manual touch test recorded

### Completed

- Recorded the developer's manual test: the build was played on the physical Android 16 phone with direct finger input, and touch controls were reported working.
- Marked the direct-finger action-button and action-response checks as passed in the test plan. Left simultaneous multitouch, safe areas, the left-handed layout and lock-on camera readability open because they were not separately reported.
- Updated roadmap tasks P1.3 and P1.5 and the current checkpoint. The Phase 1 gate remains blocked on arena replay and on-device readability.

### Build and tests

Documentation only. No build or automated test was run.

## 2026-12-04 — On-device readability fix

### Completed

- Added the project material `/Game/Materials/M_GrayboxColor`, generated by `Scripts/Editor/CreateGrayboxMaterial.py`. It exposes a `Color` vector parameter and an `EmissiveStrength` scalar. The engine's default material ignored `Color` on Android.
- Applied the material to arena blocks, the training fiend, elemental orbs and the guardian through `IFGrayboxMaterial.h`. The guardian is jade, the fiend body and head dark red, and the orbs keep their element colours with a stronger glow. The fiend's hit flash and wind-up also raise its emissive glow.
- Cooked `/Game/Materials` through `DirectoriesToAlwaysCook`, because the material is referenced only from code.
- Set `DefaultTouchInterface=None` to remove Unreal's virtual joysticks from over the custom touch HUD.
- Lowered the key light from 12 to 4 after the floor washed out on Mobile Forward without HDR.

### Build and tests

- `Scripts/BuildAndroid.ps1` built the arm64 APK and OBB; the package installed and launched on the physical Android 16 phone.
- A fresh-launch screenshot confirmed element colours, the fiend and guardian colours, readable surfaces and no engine joysticks. The developer's direct-finger session on the joystick-free build logged touch and action events.
- Scripted ADB input later failed with `Input event injection ... failed` because of the phone's USB debugging security setting, so the wind-up glow and hit flash were not seen on device.

## 2026-12-04 — Arena replay button

### Completed

- Added a REPLAY button to the mobile HUD. It reloads the current map, which restores the training fiend and all four orbs. It fires on release, which helps prevent accidental presses.
- Added an `InfernalFeast action: Replay` log line so device checks can confirm the press directly.
- Updated Known Issues, the test plan, the roadmap and the UI specification.

### Build and tests

- The developer's direct-finger session on the physical Android 16 phone reloaded the arena after Consume, Cast and melee use. The log shows the map load, a rebuilt nine-button HUD and all four orbs spawned again.
- The replay log line was added afterwards; its Android rebuild was still running when this was committed.

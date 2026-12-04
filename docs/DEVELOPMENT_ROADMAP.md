# Development Roadmap

## Phase 0 — Foundation and environment

Audit tools, establish isolated UE project and source control, write design/technical/art documents, configure Mobile Forward, create and compile the first C++ project. Record blockers accurately.

**Gate:** project opens and editor target builds; baseline configuration reviewed.

## Phase 1 — Graybox combat prototype (active)

Deliver the first Android-first playable loop in the graybox arena. Desktop targets are compilation and editor iteration aids; Android touch and device behavior define acceptance.

| Task | Status | Evidence / next action |
|---|---|---|
| P1.1 Graybox movement, melee, dodge, throwable resources and pair reactions | Implemented; runtime checks pending | Editor and Win64 targets compile; test movement, combat and reactions after a device/emulator is available. |
| P1.2 Enhanced Input desktop/gamepad context | Implemented; hands-on check pending | Runtime context is compiled. Keep as a development/controller path, not the mobile acceptance path. |
| P1.3 Landscape touch HUD and touch zones | Implemented in native UMG; Android validation pending | HUD has safe-zone health/progression, left drag movement, right drag camera and action buttons. Check layout, multitouch, response and safe areas on Android. |
| P1.4 Android toolchain and first package | Complete | Android arm64 target compiled with SDK Platform 36, Build Tools 36.0.0, NDK r28c and Java 21. Full cooked APK+OBB archived to `Artifacts/Android`; repeatable command is `Scripts/BuildAndroid.ps1`. |
| P1.5 Mobile combat usability and phase gate | Pending device install | The Pixel_10_Pro_XL AVD exits on a UE 5.8.4 Vulkan pipeline assertion before the map loads. A physical arm64 Android 16 device is detected, but its security policy rejected APK installation (`INSTALL_FAILED_USER_RESTRICTED`). Once USB installs are enabled, validate startup and touch/combat behavior on that device. |

**Gate:** repeatable Android playable loop, readable touch combat, controlled throws, three distinct resource choices, touch usability and at least one device run. Phase 2 begins only after this gate passes.

## Phase 2 — Vertical slice production

Build one original guardian, first region path, three regular enemy archetypes, elite and multi-phase boss; implement four element families, one restoration mechanic, narrative/boss sequences, HUD/menu/settings/results and versioned saving.

**Gate:** 10–15 minute slice meets playability, content, save and presentation acceptance criteria.

## Phase 3 — Art, animation, VFX and audio

Approve first-region look, source/create assets with provenance, production character pipeline, mobile materials, authored Niagara/audio cues and cinematic setup.

**Gate:** cohesive original art, licenses checked, mobile budgets measured.

## Phase 4 — Mobile UX and accessibility

Polish the Phase 1 touch baseline with left-handed layouts, remapping, accessibility, responsive screens and controller support as practical.

**Gate:** validated on multiple phone aspect ratios and controller/touch paths.

## Phase 5 — Content/progression expansion

Add more handcrafted regions, encounters, quests, collection and replayable expeditions only after the slice proves enjoyable.

## Phase 6 — Optimization and device validation

Profile physical low-, mid- and high-tier Android devices; tune tiers, memory, frame pacing, thermals, package size and loading.

**Gate:** measured frame times and sustained thermal results; unresolved device issues documented.

## Phase 7 — Release preparation

Brand/trademark review, current store policy, license audit, signed release, privacy, closed testing and eventual iOS support. No publishing, service purchases or store submissions without explicit authorization.

## Current checkpoint

UE 5.8.4, VS Build Tools 18/MSVC 14.51, Android Studio, SDK/adb on F:, Java 21 and Blender 5.2 are available. Editor and Win64 Game targets compile with the native UMG touch HUD. The project-owned `/Game/Maps/L_Graybox` loads in Editor game mode and selects `IFGrayboxGameMode`. Android arm64 compilation and full cooked APK+OBB packaging succeed. Emulator startup currently fails in Vulkan RHI before map load; Android touch, combat and physical-device checks remain pending. No local Blender MCP connector was exposed.

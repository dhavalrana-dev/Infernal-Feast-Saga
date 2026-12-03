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
| P1.4 Android toolchain and first package | Blocked | UE build reports Android SDK missing and requires NDK r27c. Configure SDK Platform 35, Build Tools 35.0.1, NDK r27c, command-line tools and adb, then package. |
| P1.5 Mobile combat usability and phase gate | Pending P1.4 | Validate movement/camera, combat, reactions, resource choices, suspension/restart and stable performance on a supported device. |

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

UE 5.8.4, VS Build Tools 18/MSVC 14.51, Android Studio on E:, Java 21 and Blender 5.2 on F: are available. Editor and Win64 Game targets compile with the native UMG touch HUD. The project-owned `/Game/Maps/L_Graybox` loads in Editor game mode and selects `IFGrayboxGameMode`. Android build attempt fails SDK validation (`Sdk: not found. Required version r27c.`); SDK Platform/Build Tools, NDK and adb are not available, so packaging and device testing are blocked. Desktop interaction remains a development aid only; Android touch and combat checks are pending. No local Blender MCP connector was exposed.

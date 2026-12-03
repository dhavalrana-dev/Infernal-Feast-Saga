# Development Roadmap

## Phase 0 — Foundation and environment

Audit tools, establish isolated UE project and source control, write design/technical/art documents, configure Mobile Forward, create and compile the first C++ project. Record blockers accurately.

**Gate:** project opens and editor target builds; baseline configuration reviewed.

## Phase 1 — Graybox combat prototype (active)

Validate third-person movement/camera, targeting, dodge, melee, object manipulation and resource sacrifice in a small handcrafted arena. Keyboard/mouse and basic gamepad bindings now use an Enhanced Input context, including sprint; add a responsive touch HUD and validate on-device. Current prototype supports five configurable two-element pair reactions; add reaction-specific presentation and validate the combat loop before advancing.

**Gate:** repeatable playable loop, readable combat, controlled throws and three clearly different resource choices; touch usability reviewed.

## Phase 2 — Vertical slice production

Build one original guardian, first region path, three regular enemy archetypes, elite and multi-phase boss; implement four element families, one restoration mechanic, narrative/boss sequences, HUD/menu/settings/results and versioned saving.

**Gate:** 10–15 minute slice meets playability, content, save and presentation acceptance criteria.

## Phase 3 — Art, animation, VFX and audio

Approve first-region look, source/create assets with provenance, production character pipeline, mobile materials, authored Niagara/audio cues and cinematic setup.

**Gate:** cohesive original art, licenses checked, mobile budgets measured.

## Phase 4 — Mobile UX and accessibility

Complete touch HUD, safe areas, left-handed layouts, controller support as practical, accessibility and responsive screens.

**Gate:** validated on multiple phone aspect ratios and controller/touch paths.

## Phase 5 — Content/progression expansion

Add more handcrafted regions, encounters, quests, collection and replayable expeditions only after the slice proves enjoyable.

## Phase 6 — Optimization and device validation

Profile physical low-, mid- and high-tier Android devices; tune tiers, memory, frame pacing, thermals, package size and loading.

**Gate:** measured frame times and sustained thermal results; unresolved device issues documented.

## Phase 7 — Release preparation

Brand/trademark review, current store policy, license audit, signed release, privacy, closed testing and eventual iOS support. No publishing, service purchases or store submissions without explicit authorization.

## Current checkpoint

UE 5.8.4, VS Build Tools 18/MSVC 14.51, Android Studio on E:, Java 21 and Blender 5.2 on F: were discovered. Editor and Win64 Game targets compile. The project-owned `/Game/Maps/L_Graybox` loads in Editor game mode and selects `IFGrayboxGameMode`. The Android SDK/NDK/platform tools are missing from checked paths; no local Blender MCP connector was exposed. No physical device was verified through adb, and hands-on combat interaction is not yet validated. Direct raw Game executable launch needs a cooked build.

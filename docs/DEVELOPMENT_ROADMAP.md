# Development Roadmap

## Phase 0 — Foundation and environment

Audit tools, establish isolated UE project and source control, write design/technical/art documents, configure Mobile Forward, create and compile the first C++ project. Record blockers accurately.

**Gate:** project opens and editor target builds; baseline configuration reviewed.

## Phase 1 — Graybox combat prototype (active)

Deliver the first Android-first playable loop in the graybox arena. Desktop targets are compilation and editor iteration aids; Android touch and device behavior define acceptance.

| Task | Status | Evidence / next action |
|---|---|---|
| P1.1 Graybox movement, melee, dodge, throwable resources and pair reactions | Implemented; runtime checks pending | Starting arena spawns all four elements; each resource choice commits once. Defeat shows a respawn countdown, successful element pairs report their reaction name, enemy hits flash, and incoming contact attacks have a visible wind-up. Locked melee and Bloom then Tide casts are verified on Android. Two casts triggered Root Snare and reduced fiend health from 80 to 22. All five pairs produced their expected single-target damage on Android. The test plan records stun timings and Root Snare healing. Root Snare damaged and stunned a nearby second fiend on Android. A distant second fiend stayed at full health. |
| P1.2 Enhanced Input desktop/gamepad context | Implemented; hands-on check pending | Runtime context is compiled. Keep as a development/controller path, not the mobile acceptance path. |
| P1.3 Landscape touch HUD and touch zones | Direct-finger touch passed in a developer manual test | HUD renders health/progression, enemy health, nearest available essence and attack/dodge cooldown countdowns, plus touch zones and action buttons. ADB taps and swipes reach the buttons and move/look zones, and the developer manually tested the build on the phone with direct finger input and reported touch working. Safe areas across aspect ratios, simultaneous multitouch and the left-handed layout remain unrecorded. |
| P1.4 Android toolchain and first package | Complete | Android arm64 target compiled with SDK Platform 36, Build Tools 36.0.0, NDK r28c and Java 21. Full cooked APK+OBB archived to `Artifacts/Android`; repeatable command is `Scripts/BuildAndroid.ps1`. |
| P1.5 Mobile combat usability and phase gate | Device run, direct touch play, readability and replay passed; wind-up and hit flash checks pending | The developer has played the build on the physical arm64 Android 16 phone with direct touch. Element tint now renders on device through the project material `M_GrayboxColor`, and the engine's virtual joysticks are off. The REPLAY button reloads the arena; in the developer's session on the phone it restored all four orbs after they had been used. The remaining gate item is a visual check of the wind-up glow and hit flash on device. Performance baselines are in `PERFORMANCE_REPORT.md`. The Pixel_10_Pro_XL AVD still exits on a UE 5.8.4 Vulkan pipeline assertion. |

**Gate:** repeatable Android playable loop, readable touch combat, controlled throws, three distinct resource choices, touch usability and at least one device run. Phase 2 begins only after this gate passes.

## Phase 2 — Vertical slice production

Build one original guardian, first region path, three regular enemy archetypes, elite and multi-phase boss; implement four element families, one restoration mechanic, narrative/boss sequences, HUD/menu/settings/results and versioned saving.

Systems this phase also needs, from the master and AAA briefs:

- Carried inventory (3 starting slots, 5 at most) with an effect-and-cost preview before each choice.
- One temporary elemental transformation or equivalent powerful ability.
- Explicit run state machine with save behaviour at each transition and duplicate-reward protection.
- Central balance data (`UIFBalanceSettings`, then Primary Data Assets) replacing hardcoded values.
- Components for health, elements, inventory, targeting and sacrifice, introduced as needed.
- A project element material, impact feedback (hit-stop, camera impulse, optional haptics) and first device profiles.
- Directory layout migration (D-009) and Git LFS rules before the first external asset.

**Gate:** 10–15 minute slice meets playability, content, save and presentation acceptance criteria.

## Phase 3 — Art, animation, VFX and audio

Approve first-region look, source/create assets with provenance, production character pipeline, mobile materials, authored Niagara/audio cues and cinematic setup.

**Gate:** cohesive original art, licenses checked, mobile budgets measured.

## Phase 4 — Mobile UX and accessibility

Polish the Phase 1 touch baseline with runtime left-handed layout selection, remapping, accessibility, responsive screens and controller support as practical. A config-level left-handed layout is implemented as groundwork.

**Gate:** validated on multiple phone aspect ratios and controller/touch paths.

## Phase 5 — Content/progression expansion

Add more handcrafted regions, encounters, quests, collection and replayable expeditions only after the slice proves enjoyable.

## Phase 6 — Optimization and device validation

Profile physical low-, mid- and high-tier Android devices; tune tiers, memory, frame pacing, thermals, package size and loading.

**Gate:** measured frame times and sustained thermal results; unresolved device issues documented.

## Phase 7 — Release preparation

Brand/trademark review, current store policy, license audit, signed release, privacy, closed testing and eventual iOS support. No publishing, service purchases or store submissions without explicit authorization.

## Current checkpoint

UE 5.8.4, VS Build Tools 18/MSVC 14.51, Android SDK/adb on F:, Java 21 and Blender 5.2 are available. Editor and Win64 Game targets compile with the native UMG touch HUD. The project-owned `/Game/Maps/L_Graybox` loads in Editor and on physical Android 16 / arm64 hardware. Full Android arm64 APK+OBB packaging succeeds; the physical phone renders the arena and HUD after fresh launch. Physical Android checks now cover single-touch movement and camera response, melee and Dodge cooldowns, Dodge protection, resource choices, elemental reactions and movement recovery after respawn. The developer has manually played the build with direct finger input and reports touch working. Simultaneous multitouch, safe areas across aspect ratios, sustained performance and thermals remain unrecorded. On-device element tint and guardian visibility are fixed; REPLAY resets the arena on device. The gate now waits only on a device check of the wind-up glow and hit flash. The black sky is tracked in Known Issues. The AVD still fails during UE 5.8.4 Vulkan initialization. No local Blender MCP connector was exposed.

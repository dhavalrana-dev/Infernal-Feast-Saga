# Technical Design

## Current baseline

- Unreal Engine 5.8.4, C++ gameplay foundations and Blueprint presentation layer.
- Android landscape is the first shipping target; desktop builds support fast iteration.
- Mobile Forward rendering; no Nanite or Lumen dependency; baked lighting where practical.
- Config-backed pair reaction tuning in the graybox; migrate to validated Primary Data Assets as the content pipeline matures. Gameplay Tags, soft references and async loading remain future architecture.
- Evaluate Gameplay Ability System only when the ability/attribute/effect requirements justify the added setup. The present greybox does not depend on GAS.

## Runtime modules

`InfernalFeast` currently owns the graybox GameMode, playable character, training enemy and elemental resource. Future feature boundaries: `Combat`, `Elements`, `Inventory`, `Progression`, `Encounters`, `Save`, `UI`, `Audio` and `Cinematics`. Keep authoritative gameplay rules in C++; expose tuning and presentation events to Blueprints/Data Assets. Avoid a large manager singleton; prefer subsystem or component ownership with explicit lifetime.

## Controls and camera

The graybox builds a runtime Enhanced Input mapping context for keyboard/mouse and basic gamepad bindings, including sprint. A native UMG `UIFMobileHUD` provides touch movement/look zones and combat/resource buttons, with a safe-zone health/progression display. Replace the prototype bindings with authored/configurable assets, then profile and validate multitouch on Android. Camera follows a spring arm with collision and bounded lag. Lock-on selection and camera assist are separate systems so the player can disable or tune assistance.

## Physics and interaction

Use a small set of collision channels, low-count active physics objects, bounded mass/speed and explicit launch impulses. Resource objects are gameplay actors with element identity and a stable interaction state. The prototype reaction resolver reads symmetric element pairs from `UIFElementReactionSettings` in `DefaultGame.ini`, then applies area damage/stun; the rules need runtime/editor validation and presentation hooks. Pool only after profiling shows spawn/GC cost warrants it.

## Content and loading

Use an Asset Manager for primary assets, soft references for optional content and async load for region transitions. The first handcrafted region is a traditional streamed level until its boundaries and memory footprint justify World Partition. Store authored element, enemy, encounter and ability definitions in Primary Data Assets/Data Tables with validation.

## Save architecture

Versioned `USaveGame` payload with stable IDs and migrations. Write via temporary slot then promote on success; keep extraction reward transaction IDs to avoid duplicates. Save checkpoint and sanctuary changes at deliberate boundaries plus app background. Add corruption fallback and interrupted-save tests before claiming persistent progress complete.

## AI and encounters

Prototype enemy uses a bounded chase/contact behavior. Production enemies should use shared perception/attack state logic, animation-driven telegraphs, encounter budgets and reusable data definitions. Boss phase changes are explicit states with checkpoint-safe recovery. Use navigation only where measured level topology needs it.

## Mobile profile plan

Define Entry, Mid, High and Flagship profiles. Scale resolution, shadows, texture pool, mesh LOD, foliage, VFX, post effects, animation rate and active AI from device capability. Initial goals: stable 30 FPS on supported entry devices and sustained 60 FPS on capable devices. Treat as goals until CPU/GPU frame time, memory, frame pacing and thermals have been measured on actual hardware.

## Build and directory

Project root contains `Config`, `Content`, `Source`, `Scripts`, and `docs`. Unreal-generated `Binaries`, `Intermediate`, `Saved` and DDC stay ignored. C++ targets are `InfernalFeast` and `InfernalFeastEditor`; engine path currently discovered at `D:/Epic Games/UE_5.8`. No third-party runtime dependency has been added.

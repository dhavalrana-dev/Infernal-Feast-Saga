# Infernal Feast Saga

An original mobile action RPG in Unreal Engine 5.8. The project is in its foundation and graybox prototype phase. Its signature choice is **Consume, Cast or Cultivate**: each magical resource can answer an immediate need, become a physical combat tool, or contribute to sanctuary restoration.

## Current build

- Engine: Unreal Engine 5.8.4 (`++UE5+Release-5.8`)
- First target: Android landscape; desktop input supports local graybox iteration
- Rendering baseline: Mobile Forward, no Lumen or Nanite dependency
- Current milestone: Android-first graybox combat and landscape touch HUD
- Status: UE Editor and Win64 game targets compile; `/Game/Maps/L_Graybox` loads in an Editor game-mode smoke run. Interaction quality and device performance remain unverified.

See [docs/README.md](docs/README.md) for the documentation index and [docs/DEVELOPMENT_ROADMAP.md](docs/DEVELOPMENT_ROADMAP.md) for milestone gates.

## Graybox controls

The graybox includes an Android landscape touch HUD with drag movement/look, combat and resource buttons, and a safe-zone health/progression display. Keyboard/mouse and gamepad bindings remain available for iteration; Android packaging and device validation are pending because the SDK/NDK toolchain is not installed.

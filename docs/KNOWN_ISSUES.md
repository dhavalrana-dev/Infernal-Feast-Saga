# Known Issues

- The Editor C++ target compiles and the startup GameMode/map load was logged; all prototype interactions still need hands-on validation.
- A project-owned `L_Graybox` map now exists and is the configured startup map; the GameMode spawns its arena contents at runtime.
- Standalone Win64 target compiles, but direct execution before cooking content hit an async archive assertion before map load. Use the Editor game-mode startup for now; cook the project before testing the standalone executable.
- Keyboard/mouse and basic gamepad input now use a runtime Enhanced Input context; bindings still need hands-on checks, and there is no touch HUD yet. Validate safe areas, customization, and mobile usability before the Android milestone.
- Lock-on rotates the camera toward the selected target; attacks are still proximity-based and do not explicitly prioritize the locked target. Manual target switching and input validation remain pending.
- Enemy presentation and player visuals are primitive placeholders; there are no animation, telegraph, hit reaction, audio or HUD assets yet.
- Elemental orbs receive per-element tint from Unreal's built-in material; five configurable pair reactions now apply area damage/stun and one can heal the player. VFX, audio, HUD feedback, reaction duration/refresh tuning and manual gameplay validation remain pending.
- Cultivate count and health are not persistent; there is no save implementation.
- Dodge currently has a cooldown and impulse, but no invulnerability frames, animation or perfect-dodge window.
- The Mobile Forward config is an initial baseline; Android compilation and device support/performance remain unverified.
- The historical `.docx` still contains former GroveQuest direction; `docs/README.md` identifies it as superseded.

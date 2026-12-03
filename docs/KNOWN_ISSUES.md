# Known Issues

- The Editor C++ target compiles and the startup GameMode/map load was logged; all prototype interactions still need hands-on validation.
- A project-owned `L_Graybox` map now exists and is the configured startup map; the GameMode spawns its arena contents at runtime.
- Standalone Win64 target compiles, but direct execution before cooking content hit an async archive assertion before map load. Use the Editor game-mode startup for now; cook the project before testing the standalone executable.
- Input currently uses legacy mappings. Replace with Enhanced Input and a touch HUD before mobile usability testing.
- Lock-on currently records a target but does not yet provide camera/attack assistance; complete and validate it in the next gameplay pass.
- Enemy presentation and player visuals are primitive placeholders; there are no animation, telegraph, hit reaction, audio or HUD assets yet.
- Elemental resource enum exists, but per-element material tint, reactions, hit effects and data-driven definitions are not yet implemented.
- Cultivate count and health are not persistent; there is no save implementation.
- Dodge currently has a cooldown and impulse, but no invulnerability frames, animation or perfect-dodge window.
- The Mobile Forward config is an initial baseline; Android compilation and device support/performance remain unverified.
- The historical `.docx` still contains former GroveQuest direction; `docs/README.md` identifies it as superseded.

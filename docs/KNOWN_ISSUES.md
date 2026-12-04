# Known Issues

- The Editor C++ target compiles and the startup GameMode/map load was logged; all prototype interactions still need hands-on validation.
- A project-owned `L_Graybox` map now exists and is the configured startup map; the GameMode spawns its arena contents at runtime.
- Standalone Win64 target compiles, but direct execution before cooking content hit an async archive assertion before map load. Use the Editor game-mode startup for now; cook the project before testing the standalone executable.
- Landscape native UMG touch HUD now provides drag movement/look, action buttons, and a safe-zone health/progression display. It compiles but has not been checked on Android; left-handed layout and remapping are not implemented.
- Android arm64 compile and full APK+OBB packaging succeed with SDK Platform 36, Build Tools 36.0.0, NDK r28c and Java 21. The Pixel_10_Pro_XL AVD installs the package but exits during UE 5.8.4 Vulkan pipeline initialization with `Assertion failed: PSO->VulkanPipeline == 0` at `VulkanPipeline.cpp:2133`, before loading the graybox map. Its OpenGL ES 3.1 path is below UE's ES 3.2 minimum. Runtime validation on a supported physical Android device remains pending.
- A physical Android 16 / arm64 device is visible to ADB, but the device canceled/blocked installation with `INSTALL_FAILED_USER_RESTRICTED`; USB install permission must be enabled on the handset before runtime validation.
- The Android package identifier is still Unreal's development placeholder `com.YourCompany.InfernalFeast`; assign the final application id before release configuration.
- Lock-on rotates the camera toward the selected target; attacks are still proximity-based and do not explicitly prioritize the locked target. Manual target switching and input validation remain pending.
- Enemy presentation and player visuals are primitive placeholders; there are no animation, telegraph, hit reaction, audio or HUD assets yet.
- Elemental orbs receive per-element tint from Unreal's built-in material; five configurable pair reactions now apply area damage/stun and one can heal the player. VFX, audio, HUD feedback, reaction duration/refresh tuning and manual gameplay validation remain pending.
- Cultivate count and health are not persistent; there is no save implementation.
- Dodge currently has a cooldown and impulse, but no invulnerability frames, animation or perfect-dodge window.
- The Mobile Forward config is an initial baseline; Android compilation and device support/performance remain unverified.
- The historical `.docx` still contains former GroveQuest direction; `docs/README.md` identifies it as superseded.

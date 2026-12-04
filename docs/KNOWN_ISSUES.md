# Known Issues

- The Editor C++ target compiles and the startup GameMode/map load was logged; all prototype interactions still need hands-on validation.
- A project-owned `L_Graybox` map now exists and is the configured startup map; the GameMode spawns its arena contents at runtime.
- Standalone Win64 target compiles, but direct execution before cooking content hit an async archive assertion before map load. Use the Editor game-mode startup for now; cook the project before testing the standalone executable.
- Landscape native UMG touch HUD now renders on a physical Android 16 / arm64 phone, including health/progression, eight action buttons and default touch sticks. The player explicitly configures GameAndUI routing; ADB taps now produce action callbacks and swipes enter move/look zones. Left-handed layout, remapping and direct-finger hit-area usability remain unvalidated.
- Android arm64 compile and full APK+OBB packaging succeed with SDK Platform 36, Build Tools 36.0.0, NDK r28c and Java 21. The Pixel_10_Pro_XL AVD installs the package but exits during UE 5.8.4 Vulkan pipeline initialization with `Assertion failed: PSO->VulkanPipeline == 0` at `VulkanPipeline.cpp:2133`, before loading the graybox map. Its OpenGL ES 3.1 path is below UE's ES 3.2 minimum. Physical-device startup rendering is confirmed; gameplay input validation remains pending.
- On the physical Android 16 / arm64 device, the APK and OBB install and `GameActivity` launches; the process remains alive and UE saves a Vulkan pipeline cache. Fresh launch renders the map and HUD. ADB taps and swipes confirm button callbacks and move/look zone routing; direct-finger comfort and multitouch remain to be tested.
- The Android package identifier is still Unreal's development placeholder `com.YourCompany.InfernalFeast`; assign the final application id before release configuration.
- Lock-on rotates the camera toward the selected target; attacks are still proximity-based and do not explicitly prioritize the locked target. Manual target switching and input validation remain pending.
- Enemy presentation and player visuals are primitive placeholders; the enemy has a brief hit flash and an orange material attack wind-up, but animation, richer hit reactions, audio and authored HUD assets are still pending.
- Elemental orbs receive per-element tint from Unreal's built-in material; five configurable pair reactions now apply area damage/stun, one can heal the player, and the mobile HUD reports the reaction name briefly. Reaction presentation beyond the label, tuning and hands-on gameplay validation remain pending.
- Cultivate count and health are not persistent; there is no save implementation.
- Dodge follows movement input and falls back to the character's facing direction. The first 0.20 seconds protect against incoming damage. Dodge animation and perfect-dodge rewards are pending.
- The Mobile Forward config is an initial baseline; Android compilation and device support/performance remain unverified.
- The historical `.docx` still contains former GroveQuest direction; `docs/README.md` identifies it as superseded.

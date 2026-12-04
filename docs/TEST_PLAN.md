# Test Plan

Editor and Win64 compilation have passed. Android startup and visual HUD rendering are confirmed on physical Android 16 hardware; Android touch behavior defines the gameplay acceptance path.

## Current graybox checks

- [x] Editor target compiles with the installed Unreal 5.8.4 toolchain (MSVC 14.51; caution logged by UBT).
- [x] Editor and standalone Win64 targets compile with the Enhanced Input graybox context.
- [x] Editor and standalone Win64 targets compile with the native UMG landscape touch HUD.
- [x] Pre-HUD Editor game-mode smoke loaded `/Game/Maps/L_Graybox` and selected `IFGrayboxGameMode` (older log entry; not evidence that the new HUD ran).
- [x] Android arm64 target compiles with SDK Platform 36, Build Tools 36.0.0, NDK r28c, Java 21 and adb.
- [x] Full Android cooked package creates `InfernalFeast-arm64.apk` and its OBB; installation succeeds on the Pixel_10_Pro_XL AVD.
- [ ] AVD reaches `/Game/Maps/L_Graybox`: blocked by UE 5.8.4 Vulkan RHI assertion `PSO->VulkanPipeline == 0` during startup. AVD OpenGL ES 3.1 fallback is below UE's supported ES 3.2 minimum. Physical Android startup is confirmed.
- [x] Physical Android 16 / arm64 APK and OBB install; `GameActivity` launches and remains alive. UE writes a Vulkan pipeline cache on the phone.
- [x] On physical Android 16 / arm64 hardware, a fresh launch visibly renders `/Game/Maps/L_Graybox`, player health/progression, nearest-enemy health at 80/80, nearest essence `BLOOM`, eight action buttons and default touch sticks in landscape.
- [x] Latest defeat/respawn package installs and launches on the physical Android 16 phone; the game window has focus and startup logs confirm the eight-button HUD and all four starting resources. Captured a visible startup frame at `Artifacts/Android/physical-defeat-startup.png`.
- [x] Reaction-feedback package compiles for Android arm64, installs and launches on the physical phone; the arena and existing HUD remain visible. The later locked-cast check below confirms the Root Snare banner.
- [x] Enemy hit-feedback package compiles, installs and launches on the physical Android 16 phone; startup logs confirm the HUD and four resources. The enemy flash itself awaits a combat interaction check.
- [x] Enemy-attack telegraph package builds, installs and launches on the physical phone; `GameActivity` has focus and the game process remains alive. Confirming the wind-up, hit timing and dodge cancellation remains pending.
- [x] On physical Android, the unlocked fiend health bar showed 80 initially, 46 after Heavy and 28 after Light. A finishing Heavy removed the bar.
- [x] Verify action-button hit areas and effects with direct finger input. Developer manual test, 2026-12-04: the developer played the build on the physical Android phone with direct finger input and reported that touch controls work as expected.
- [x] Fresh physical Android launch logs GameAndUI with touch/click enabled; ADB touchscreen tap reaches Light action callback and swipes enter the configured move and look zones.
- [ ] Confirm direct-finger movement and right-side camera drag work together with multitouch and feel reliable. The developer's manual test found touch working; simultaneous two-finger move and look was not separately recorded.
- [x] On physical Android 16 with lock off, read `PlayerController.ControlRotation` before and after right-side ADB swipes. A horizontal swipe from (1500, 450) to (1900, 450) changed yaw from 0° to 106.3° with pitch at 0°. A vertical swipe from (1700, 450) to (1700, 650) changed pitch to 53.6° with yaw steady. Each swipe lasted 500 ms.
- [x] On physical Android 16, send a 1.2-second ADB swipe from (100, 500) to (470, 500), then swipe back. Guardian capsule reads showed Y at 0 cm before input, 392.6 cm after the rightward swipe, and −21.1 cm after the leftward swipe. Capsule height stayed at 64.15 cm.
- [ ] HUD respects phone/tablet safe areas and landscape aspect ratios; action hit areas are comfortable.
- [ ] Launch with `bLeftHandedLayout=True` in `[/Script/InfernalFeast.IFMobileHUD]`; confirm mirrored action cluster, right-side movement and left-side look zones on a phone.
- [x] On device, light/heavy attacks, dodge, lock-on and sprint respond reliably. Covered by the developer's manual touch test on the physical phone.
- [x] On physical Android 16, hold Sprint for 1.6 seconds with an ADB stationary touch. Console reads of the guardian's `MaxWalkSpeed` showed 430 cm/s before the press, 650 cm/s during the hold and 430 cm/s after release. Simultaneous movement and Sprint with direct touch still need a play check.
- [x] On physical Android, a Light tap 34 ms after Heavy reached the HUD while the shared cooldown was active. Fiend health stayed at 46. Both buttons displayed the countdown, then restored their labels. The next Light reduced fiend health to 28.
- [x] On physical Android 16, an ADB tap triggered Dodge. A screenshot during recovery showed `0.8s` on the Dodge button, and a screenshot after cooldown showed `DODGE` again.
- [x] On physical Android 16, set guardian health to 60 in the development console, then tap Consume on Bloom. Vitality rose to 86 and seeds stayed at zero. Cultivate on Tide and then Spark raised seeds to one and two while vitality stayed at 86. After each choice, `getall IFElementalResource Element` showed only the selected orb had disappeared. The locked Cast checks below cover the projectile outcome.
- [x] The essence hint advanced from Bloom to Tide to Spark to `NO RESOURCE IN REACH`. With only Ember left outside reach, tapping Cultivate, Consume and Cast again left Ember present, vitality at 86, seeds at two and the fiend at full health.
- [x] Physical Android startup log records one graybox resource for each element enum: Ember (0), Tide (1), Bloom (2) and Spark (3).
- [x] On the physical Android 16 phone, acquire Lock from the starting position and tap Cast twice. Bloom reduced fiend health from 80 to 56. Tide reduced it to 22, consistent with a second 24-damage hit plus 10 Root Snare damage. The essence hint advanced from Bloom to Tide to no resource in reach.
- [x] The HUD displayed `ROOT SNARE!` after the second impact and cleared it afterward. The Unreal log recorded the reaction on the training enemy.
- [x] On the physical Android 16 phone, use the development console to set guardian health before each fresh encounter. Tap Lock, then cast Bloom and Tide. Root Snare raised vitality from 60 to 74 in one run and from 96 to the cap of 100 in another. The enemy label showed `STUNNED` on impact and cleared after recovery. The game-time log intervals were 0.912 and 0.913 seconds for the configured 0.9-second stun.
- [x] All five configured pairs produced their named banner and expected damage on one training fiend. See the Android measurements below.
- [x] Readability package (project material `M_GrayboxColor`, engine joysticks off, key light 4) installs and launches on the physical Android 16 phone. A fresh-launch screenshot shows Spark yellow, Bloom green, Tide blue and Ember orange orbs, a dark red fiend, a jade guardian, grey walls, brown blocks and a slate floor. No engine joystick rings are drawn, and the nine-button HUD and move hint remain readable.
- [x] The developer's direct-finger session on the joystick-free build logged 22 touch and action events, including Cast, Dodge, Heavy and Light.
- [x] In the developer's direct-finger session on physical Android 16, after Consume, Cast and melee use, the arena reloaded at 12:13:59 UTC. The log shows `LoadMap /Game/Maps/L_Graybox`, a rebuilt nine-button HUD and all four orbs spawned again. REPLAY is the only in-game path that reloads the map; the replay build adds an `InfernalFeast action: Replay` log line for direct confirmation.
- [ ] Light and heavy attacks damage the enemy at their intended ranges.
- [ ] Confirm melee and thrown-resource hits produce a brief enemy hit flash and that it returns to its base appearance.
- [x] On physical Android 16, use `BugItGo 325 140 110 0 0 0` to enter melee range, then `BugItGo -600 -600 110 0 0 0` to leave 233 ms later. Vitality stayed at 100 after waiting beyond the 0.5-second wind-up. On returning to the first position and staying close for 683 ms, vitality fell to 92.
- [ ] Visually confirm the fiend glows during the wind-up and verify that a stun interrupts an attack already in progress.
- [ ] Hold the movement stick sideways and tap Dodge. Check that the dodge follows the stick, then release the stick and confirm an idle dodge follows the character's facing direction.
- [x] On physical Android 16, start a fresh arena, use `BugItGo 325 140 110 0 0 0`, and send an ADB Dodge tap about 0.38 seconds after the console command returns. The game logged `dodged incoming hit` 100 and 102 ms after the Dodge callback in two runs, with vitality still at 100. In the second run, return to melee range after the window expires and allow another strike. Vitality dropped to 92.
- [x] On physical Android 16, repeat the timed fiend setup with an earlier Dodge. After the teleport command returns, wait 0.20 seconds, tap Dodge, wait 0.15 seconds and tap again. The HUD logged both taps 200 ms apart, inside the 0.85-second cooldown. The fiend strike reduced vitality from 100 to 92, consistent with the second tap leaving the original protection window unchanged.
- [x] On the flat graybox floor on physical Android, the guardian capsule started at Z=64.15 cm and rose to 66.17 cm 85 ms after a stationary ADB Dodge tap. It settled at Z=64.15 cm after each of two dodges. X advanced from 0 to 136.08 cm and then 272.13 cm, with Y at zero. This check sampled landing height on flat ground.
- [x] On the physical Android phone, ADB taps acquired and released the training enemy. At melee range the locked health bar showed 62/80 after Light and 28/80 after Heavy. Releasing lock restored the nearest-enemy label.
- [x] On physical Android 16, use `BugItGo 300 35 110 0 0 0`, summon `/Script/InfernalFeast.IFTrainingEnemy`, then use `BugItGo 305 90 110 0 0 0`. Tap Lock and Light. Per-actor health reads showed the summoned fiend at 62/80 and the original at 80/80. Release Lock and tap Light after cooldown. Their health fell to 44/80 and 62/80 respectively, confirming both could be hit from that position.
- [ ] Assess lock-on camera readability while steering with direct touch.
- [ ] Nearby resource can be launched, consumed or cultivated; confirm a thrown resource is marked spent and cannot be selected again.
- [x] On physical Android 16, set vitality to 8 in the development console and move near the fiend with `BugItGo 350 140 110 0 0 0`. A normal fiend strike caused defeat. The HUD showed `FALLEN RETURNING IN 1.2` during the countdown. The log recorded a return to the graybox start 1.497 seconds after defeat, and vitality returned to 100. An ADB tap on Cultivate after respawn earned one seed from Bloom.
- [x] On physical Android 16, send Light and Cultivate during the defeat countdown. Console reads before respawn showed the fiend at 80 health and the guardian at zero seeds. Neither button produced a callback.
- [x] For the movement check, set vitality to 8, use `BugItGo 350 140 64.15 0 0 0`, then immediately issue `Walk` to clear Ghost mode and restore collision. After the fiend strike, a 400 ms left-zone swipe reached the HUD during defeat. Capsule coordinates stayed at (350, 140, 64.15) cm. After respawn at (0, 0, 64.15) cm, the same swipe moved the guardian to Y=110.23 cm at the same floor height.

The standalone Win64 target compiles. Directly starting that un-cooked executable produced an async archive assertion before the world load; do not treat the raw executable as a runtime validation. Cook/package it before standalone execution. The Editor game-mode smoke is startup-only; it does not validate the Enhanced Input bindings.

Android build and package: `Scripts/BuildAndroid.ps1` completed Android arm64 compilation, cooking, staging, APK packaging and OBB creation. The AVD installs both, then exits during Vulkan pipeline initialization before loading the map. The exact assertion is in UE 5.8.4 `VulkanPipeline.cpp:2133`. The physical Android 16 / arm64 phone installs both files, launches `GameActivity`, and visibly renders the graybox map and HUD on fresh launch. ADB taps reached combat and resource actions. Direct-finger usability, the hit flash, attack telegraph and dodge timing still need hands-on play.

## Android reaction measurements

On a physical Android 16 phone running the arm64 Development build, start a fresh encounter, lock the training fiend and cast two nearby essences. For the four pairs beyond the default Bloom and Tide, use the development console to set the nearby orb element before each cast. Confirm the element in the HUD, then tap Cast. Each fiend started at 80 health and had 56 after the first hit. Stun intervals below use the fiend's game-time log timestamps.

| Cast order | HUD reaction | Health after second hit | Configured stun | Observed stun |
|---|---|---:|---:|---:|
| Bloom then Tide | Root Snare | 22 | 0.900 s | 0.912–0.913 s |
| Ember then Bloom | Wildfire | 10 | 0.450 s | 0.467 s |
| Tide then Spark | Conductive Arc | 14 | 0.750 s | 0.763 s |
| Ember then Tide | Steam Burst | 20 | 0.300 s | 0.316 s |
| Ember then Spark | Volatile Burst | 6 | 0.250 s | 0.265 s |

## Vertical slice test areas

Combat: hit windows, interruption, parry/perfect dodge, target switching, boss phases. Elements: all authored combinations, reaction limits, accessibility cues. Resources/save: inventory limits, duplicate reward prevention, interrupted save, migration, suspend/resume. UI: aspect ratio, safe areas, touch sizes, left-hand mode, controller, reduced motion. Performance: high enemy/interactable/VFX counts, memory across repeated runs, sustained frame pacing and thermal test. Release: licenses, package identifiers and signed test build.

## Reporting

### Phase 1 Android check — Root Snare against two fiends

On a physical Android 16 phone running arm64 Development commit `e2b0281`, start a fresh arena for each run. In the Unreal development console, use `BugItGo 290 290 120 0 0 0` for the nearby setup or `BugItGo -650 -650 120 0 0 0` for the distant setup. Run `summon /Script/InfernalFeast.IFTrainingEnemy`, then return with `BugItGo 0 0 110 0 0 0`. Tap Lock, cast Bloom, then cast Tide. Use `getall IFTrainingEnemy CurrentHealth` before casting and after each impact to track each actor independently.

| Second fiend placement | Direct target health | Other fiend health | Stun starts on second impact |
|---|---|---|---|
| Near the original fiend | 80 → 56 → 22 | 80 → 80 → 70 | Both at game time 11.542 s |
| Across the arena | 80 → 56 → 22 | 80 → 80 → 80 | Only the direct target at 11.664 s |

The nearby fiend took the configured 10 reaction damage and received the 0.9-second stun. These runs cover two placements. The exact 210 cm radius boundary remains unmeasured.

Record command, engine/build version, device model/OS, scenario, result and logs. Mark hardware checks pending if no target device is available; never infer physical device performance from desktop runs.

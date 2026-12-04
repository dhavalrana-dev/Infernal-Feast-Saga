# Performance Report

Record measured results only. Do not infer device performance from desktop runs or from the Editor.

## Status

Short foreground idle runs on a physical Android 16 phone (ADB model `23127PN0CG`) established baselines for process memory and frame presentation cadence. CPU and GPU frame times, repeated-run memory growth, and sustained gameplay performance and thermals still need measurement. The Pixel_10_Pro_XL emulator fails during UE 5.8.4 Vulkan initialization.

## Targets (from the technical design)

| Measure | Target |
|---|---|
| Entry-supported devices | Stable 30 FPS (about 33.3 ms frame time or lower) |
| Capable devices | Sustained 60 FPS (about 16.7 ms frame time or lower) |
| Sustained play | No severe thermal degradation over a 20–30 minute session |
| Repeated runs | No progressive memory growth |
| Initial download | Under 150 MB if achievable without hurting quality |

Device profiles are planned as Entry, Mid, High and Flagship. None are configured yet.

## Measurements

| Date | Build / commit | Device / OS | Scenario | CPU ms | GPU ms | Memory | Frame pacing | Thermal | Tool |
|---|---|---|---|---:|---:|---|---|---|---|
| 2026-12-04 | arm64 Development, `e2b0281` gameplay build | `23127PN0CG`, Android 16 / API 36 | Fresh process, foreground graybox idle, samples at approximately 15, 25 and 35 s after launch | — | — | PSS 486,241 / 481,560 / 481,371 KiB. RSS 663,256 / 658,752 / 658,524 KiB | — | — | `adb shell dumpsys meminfo com.YourCompany.InfernalFeast` |

## Method

### Android compositor baseline

On 2026-12-04, sample the arm64 Development build (`e2b0281`) for 30 seconds with the graybox idle in the foreground on device `23127PN0CG` (Android 16). Enable and clear SurfaceFlinger TimeStats, wait 30 seconds, dump the counters, then disable them. Use the game's Unreal `SurfaceView` BLAST layer in the dump rather than the global compositor totals.

The layer reported 1,816 frames, one dropped frame and one janky frame out of 1,815 timeline frames. The present-to-present histogram counted 1 interval in the 8 ms bucket, 1,814 in the 16 ms bucket and 1 in the 24 ms bucket. The layer requested 60 FPS. TimeStats separately flagged application buffer stuffing on 1,815 timeline frames. This short sample measures presentation cadence. CPU and GPU render times, input latency and sustained play remain unmeasured.

### Android scripted gameplay sample

On the same device and build, capture 30.02 seconds after a fresh launch using the same SurfaceFlinger TimeStats method. Send Lock, two Cast taps and Unlock, then repeat nine cycles of opposing movement and camera swipes followed by Light and Dodge taps. This is a short scripted input load. It does not establish sustained combat or confirm every tap landed a hit.

The game layer reported 1,812 frames and zero drops. Present-to-present buckets were 8 ms (13), 16 ms (1,787), 24 ms (8) and 25 ms (4). SurfaceFlinger attributed all 16 reported janky frames out of 1,811 timeline frames to compositor scheduling and flagged buffer stuffing on all 1,811. The short idle sample reported one janky frame. Engine CPU and GPU timing and thermal behavior remain unmeasured.

### Android repeated-launch memory

Using the same Android 16 phone and Development build, force-stop the app and start `com.epicgames.unreal.SplashActivity` for each run. Wait 20 seconds, sample with `adb shell dumpsys meminfo com.YourCompany.InfernalFeast`, and confirm that `GameActivity` has window focus.

| Launch | PID | PSS (KiB) | RSS (KiB) |
|---|---:|---:|---:|
| 1 | 30000 | 493,872 | 670,756 |
| 2 | 30371 | 476,301 | 652,292 |
| 3 | 31010 | 474,499 | 650,352 |

Memory did not rise across these three fresh processes.

### Android arena reload memory

In one fresh game process on the same phone and build, sample memory 15 seconds after launch and 15 seconds after each of three development console commands, `open /Game/Maps/L_Graybox`. The Unreal log recorded the initial map load and all three reloads in PID 32280.

| Sample | PSS (KiB) | RSS (KiB) |
|---|---:|---:|
| Initial launch | 474,272 | 649,680 |
| Reload 1 | 462,164 | 638,088 |
| Reload 2 | 461,765 | 637,696 |
| Reload 3 | 462,027 | 637,952 |

After the first reload, PSS stayed within a 399 KiB range. The samples cover idle map reloads. Memory growth during repeated combat in one loaded arena and over longer sessions remains unmeasured.

### Android short thermal sample

On the same Android 16 phone and Development build, run three blocks of eight cycles of movement and camera swipes followed by Light and Dodge taps. Keep GameActivity in the foreground. Sample `adb shell dumpsys thermalservice` and `adb shell dumpsys battery` before input and after each block.

| Elapsed (s) | Android thermal status | Battery temperature |
|---|---:|---:|
| 0 | 0 | 36.0 °C |
| 21.0 | 0 | 36.0 °C |
| 42.1 | 0 | 36.0 °C |
| 63.2 | 0 | 36.0 °C |

Android reported AC power throughout. The samples establish a short baseline. The 20–30 minute thermal target and frame pacing over that duration remain unmeasured.

Use `stat unit`, `stat fps`, Unreal Insights and Android GPU and system profiling tools where available. For each run, record the command, build configuration, commit, device model, OS version, scenario, duration and results. Repeat runs to check memory growth and thermal behavior.

## Package size

Local development artifacts measured on 2026-12-04 totaled 166,226,643 bytes (166.23 MB). The APK was 116,399,202 bytes and the OBB was 49,827,441 bytes. Store delivery size remains unmeasured.

# Performance Report

Record measured results only. Do not infer device performance from desktop runs or from the Editor.

## Status

A short foreground idle run established the first process memory baseline on one physical phone. Frame time, pacing, thermals and repeated-run memory growth still need measurement. The Pixel_10_Pro_XL emulator fails during UE 5.8.4 Vulkan initialization.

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

Use `stat unit`, `stat fps`, Unreal Insights and Android GPU and system profiling tools where available. For each run, record the command, build configuration, commit, device model, OS version, scenario, duration and results. Repeat runs to check memory growth and thermal behavior.

## Package size

Local development artifacts measured on 2026-12-04 totaled 166,226,643 bytes (166.23 MB). The APK was 116,399,202 bytes and the OBB was 49,827,441 bytes. Store delivery size remains unmeasured.

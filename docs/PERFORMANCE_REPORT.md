# Performance Report

Record measured results only. Do not infer device performance from desktop runs or from the Editor.

## Status

No performance measurement has been taken yet. The arm64 Development build installs and runs on one physical phone (ADB model `23127PN0CG`, Android 16 / API 36), but frame time, memory, frame pacing and thermals have not been captured. The Pixel_10_Pro_XL emulator cannot be used: it fails during UE 5.8.4 Vulkan initialization.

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
| — | — | — | No measurements yet | — | — | — | — | — | — |

## Method

### Android compositor baseline

On 2026-12-04, sample the arm64 Development build (`e2b0281`) for 30 seconds with the graybox idle in the foreground on device `23127PN0CG` (Android 16). Enable and clear SurfaceFlinger TimeStats, wait 30 seconds, dump the counters, then disable them. Use the game's Unreal `SurfaceView` BLAST layer in the dump rather than the global compositor totals.

The layer reported 1,816 frames, one dropped frame and one janky frame out of 1,815 timeline frames. The present-to-present histogram counted 1 interval in the 8 ms bucket, 1,814 in the 16 ms bucket and 1 in the 24 ms bucket. The layer requested 60 FPS. TimeStats separately flagged application buffer stuffing on 1,815 timeline frames. This short sample measures presentation cadence. CPU and GPU render times, input latency and sustained play remain unmeasured.

Use `stat unit`, `stat fps`, Unreal Insights and Android GPU and system profiling tools where available. For each run, record the command, build configuration, commit, device model, OS version, scenario, duration and results. Repeat runs to check memory growth and thermal behavior.

## Package size

Not recorded. Record the APK and OBB sizes from `Artifacts/Android` on the next package build.

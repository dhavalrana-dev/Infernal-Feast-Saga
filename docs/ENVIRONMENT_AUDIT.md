# Environment Audit — 2026-12-03

## Workspace and repository

- Workspace: `F:/Working/Infernal Feast Saga`.
- Initially contained one historical GroveQuest Word document; no project code, Git repository or `AGENTS.md` was present.
- Gearbound was not found in the workspace and was not opened or modified.
- Git repository initialized for Infernal Feast Saga; initial README commit pushed to the requested GitHub `main` remote.

## Installed development tools

| Tool | Observation |
|---|---|
| Unreal Engine | `D:/Epic Games/UE_5.8`, version 5.8.4, promoted build, changelist 58902052 |
| UnrealEditor | `D:/Epic Games/UE_5.8/Engine/Binaries/Win64/UnrealEditor.exe` exists |
| UnrealBuildTool | UE 5.8 UBT executable exists |
| Visual Studio Build Tools | VS 18 BuildTools, MSVC 14.51.36231, Windows SDK 10.0.26100.0 and `vcvars64.bat` exist |
| Android Studio | Installed at `E:/Android/Android Studio/bin/studio64.exe`; version not checked |
| Android SDK / adb | SDK at `F:/Android/Sdk`; `adb` 37.0.3. Installed platforms: android-35, android-36, android-37.0; Build Tools 36.0.0. UE Android compile and package succeeded using platform android-36. |
| Android NDK | `F:/Android/Sdk/ndk/28.2.13676358`, NDK r28c. UE 5.8.4 accepted it and compiled the arm64 target, although Epic's documented baseline is r27c. |
| Java | Temurin OpenJDK 21.0.13.1 at `D:/Java/jdk-21/bin/java.exe`; matches the UE 5.8 Android Java major version |
| Android AVD data | `D:/Android/avd/Pixel_10_Pro_XL.avd`; Android 17/API 37, x86_64, Google Play image. ARM64 APK installs, but runtime validation fails in UE's Vulkan pipeline initialization (see Known Issues). No physical Android device was enumerated. |
| Unreal Derived Data Cache | `D:/UnrealCache/DerivedDataCache`, detected by UE during cook |
| Flutter | Checkout at `E:/flutter`; not used by the native Unreal Android target |
| Blender | Blender 5.2 installed at `F:/Program Files/Blender Foundation/Blender 5.2/blender.exe` |
| Blender MCP | No local Blender MCP connector/tool is exposed in this session. Local Blender Python remains available as a fallback. |
| Physical Android device | ADB detects model `23127PN0CG`, arm64-v8a, Android 16/API 36. The APK and OBB install, and UE `GameActivity` visibly renders the graybox map and HUD on fresh launch. Automated taps on HUD action buttons lead to a black follow-up capture while the app process remains alive; input behavior needs further validation. |

## Available capacity

Filesystem drives C:, D:, E: and F: are mounted; exact free space and GPU details were not captured. UE's startup log reported 8 physical cores and about 24 GB RAM. Epic's current recommended UE development hardware lists 32 GB RAM, so editor/shader workloads may be memory constrained.

## Compatibility check

Epic's UE 5.8 Android requirements list Android Studio Koala 2024.1.2 Patch 1, SDK 35 recommended (34 minimum to compile), NDK r27c, Build Tools 35.0.1 and OpenJDK 21. The local UE 5.8.4 build also compiled and packaged successfully with the discovered SDK Platform 36, Build Tools 36.0.0 and NDK r28c. Android's SDK Manager guide confirms platform-tools (`adb`), command-line tools and at least one SDK platform are separate packages.

Epic's UE 5.8 release notes list VS 2022/2026 as supported and MSVC 14.50 as recommended. This workspace has MSVC 14.51: newer than preferred, but the UE 5.8.4 Editor target compiled successfully with a caution.

## Blockers and remediation

1. **Android runtime validation:** a full arm64 APK+OBB installs and visibly renders the map/HUD on the physical Android 16 phone. Validate touch and gameplay actions directly; investigate the black follow-up captures after automated action-button taps. The Pixel AVD exits on an Unreal Vulkan PSO assertion before loading the game world. No software was installed during this audit.
2. **Blender MCP connection:** local Blender 5.2 is available, but the requested local MCP connector is not. Blender Python scripts are a viable local workflow if needed.
3. **Compiler caution:** keep MSVC 14.51 noted; editor target compilation succeeded. Check future toolchain changes against UE's recommended 14.50 line.

## Official references checked — 2026-12-03

- [Epic: Android Development Requirements for UE 5.8](https://dev.epicgames.com/documentation/zh-cn/unreal-engine/android-development-requirements-for-unreal-engine)
- [Epic: UE 5.8 release notes](https://dev.epicgames.com/documentation/en-us/unreal-engine/unreal-engine-5-8-release-notes)
- [Android: Update the IDE and SDK tools](https://developer.android.com/studio/intro/update)
- [Epic: Hardware and Software Specifications](https://dev.epicgames.com/documentation/en-us/unreal-engine/hardware-and-software-specifications-for-unreal-engine?application_version=5.8)

Initial path checks missed Android Studio, Blender and the Android SDK because they were installed on non-standard drives; this report records the corrected inventory. Android paths and SDK package versions were supplied by the user and verified locally.

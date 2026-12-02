# Windows 11 self-hosted build runner (UE 5.5)

This is the zero-subscription build path for OperationFrontier. GitHub Actions schedules the job; your Windows PC performs the Unreal Engine build locally. Your PC must be powered on and the runner service online when you start a package workflow.

## 1. Confirm Unreal Engine 5.5

Use the Unreal Engine 5.5 installation already present on the development PC. Do not install UE 5.8 for this project. Find the exact engine root: it is the directory containing `Engine\Build\BatchFiles\RunUAT.bat`.

Set a Windows **system** environment variable named `UE_5_5_ROOT` to that exact directory. Example only: `E:\Epic Games\UE_5.5`. The example is not a claim about the actual installation path. Restart the GitHub Actions runner service after changing the variable.

## 2. Confirm the C++ toolchain

Install Visual Studio 2022 Community components:
- **Game development with C++**
- **Desktop development with C++**
- MSVC x64/x86 build tools
- A compatible Windows SDK

The installed Visual Studio 2022 instance should be complete and launchable. UnrealBuildTool will report any missing compiler or SDK components during a real build.

## 3. Confirm the existing GitHub Actions runner

1. Open https://github.com/DADADADA1111332/OperationFrontier
2. Go to **Settings > Actions > Runners**.
3. Confirm the Windows x64 runner is **Idle/Online**.
4. Confirm it has the custom label `unreal-engine-5-5`. Do not add a 5.8 label for this project.

The packaging workflow targets `self-hosted`, `Windows`, `X64`, and `unreal-engine-5-5`.

## 4. Build and package

1. Keep the PC on and confirm the runner is online.
2. Open the repository's **Actions** tab.
3. Select **Package Windows (UE 5.5)**.
4. Choose **Run workflow** on branch `main`.
5. If successful, download the `OperationFrontier-Windows` artifact from the run summary.

The workflow deliberately requires `UE_5_5_ROOT` instead of guessing an installation path. It verifies that the directory contains `Engine\Build\BatchFiles\RunUAT.bat` before starting.

## Security and cost notes

- This setup does not require a paid cloud build service. It uses the PC's electricity, internet connection, and storage.
- Keep packaging manually dispatched. Do not run untrusted pull-request code on the self-hosted runner.
- The Linux source-validation workflow checks repository structure and Python syntax only. It does not compile Unreal C++, cook assets, or run the game.
- A successful Windows package workflow proves that the build/cook/package pipeline completed; it does not replace in-game playtesting on the target PC.

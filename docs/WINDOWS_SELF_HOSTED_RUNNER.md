# Windows 11 self-hosted build runner (UE 5.8)

This is the local, no-paid-cloud build path for OperationFrontier. GitHub Actions schedules the job; your Windows PC performs the Unreal Engine build. Keep the PC powered on and the existing self-hosted runner online when starting a package workflow.

## 1. Confirm Unreal Engine 5.8

Use the Unreal Engine 5.8 installation already present on the development PC. Find the exact engine root: the directory containing `Engine\Build\BatchFiles\RunUAT.bat`.

Set a Windows **system** environment variable named `UE_5_8_ROOT` to that exact directory. Do not copy the example path blindly; use the folder that actually contains RunUAT.bat. Restart the GitHub Actions runner service after changing the variable.

## 2. Confirm Visual Studio 2022

The installed Visual Studio 2022 Community instance must include:
- Game development with C++
- Desktop development with C++
- MSVC x64/x86 build tools
- A Windows SDK supported by your UE 5.8 installation

A complete, launchable Visual Studio installation is a useful prerequisite, but only an actual UnrealBuildTool build can confirm all compiler components are suitable.

## 3. Confirm the existing runner

1. Open https://github.com/DADADADA1111332/OperationFrontier
2. Go to **Settings > Actions > Runners**.
3. Confirm the existing Windows x64 self-hosted runner is **Idle/Online**.

The packaging workflow uses the standard `self-hosted`, `Windows`, and `X64` labels, so no custom Unreal-version label change is required.

## 4. Build and package

1. Keep the PC on and the runner online.
2. Open the repository **Actions** tab.
3. Select **Package Windows (UE 5.8)**.
4. Choose **Run workflow** on branch `main`.
5. Download `OperationFrontier-Windows-UE5.8` from the run summary if the job succeeds.

The workflow checks the environment variable, verifies RunUAT.bat exists, and checks that the project's EngineAssociation is 5.8 before building.

## Important validation boundaries

- The Linux source-validation workflow checks repository structure and Python syntax. It does not compile Unreal C++, cook assets, launch the game, or verify gameplay.
- The Windows package workflow performs a real BuildCookRun build/cook/stage/package using the local UE 5.8 installation. A successful run is stronger evidence, but in-game playtesting is still required.
- This setup does not require a paid cloud build service; it uses the PC's electricity, internet connection, and storage.
- Keep packaging manually dispatched. Do not execute untrusted pull-request code on the self-hosted runner.

# Windows 11 self-hosted build runner (UE 5.8)

This is the zero-subscription build path for OperationFrontier. GitHub Actions schedules the job; your Windows PC performs the Unreal Engine build locally. Your PC must be powered on and the runner service online when you start a package workflow.

## 1. Install Unreal Engine 5.8

Install Unreal Engine 5.8 through Epic Games Launcher. This repository's package workflow currently expects the engine root at `E:\Epic Games\UE_5.8`. The root must contain `Engine\Build\BatchFiles\RunUAT.bat`.

## 2. Install the C++ toolchain

Install Visual Studio 2022 Community and select:
- **Game development with C++**
- **Desktop development with C++**
- MSVC x64/x86 build tools
- A Windows 11 SDK

The exact compiler and SDK requirements should match the installed UE 5.8 release notes and the components offered by Visual Studio Installer.

## 3. Register this PC as a GitHub Actions runner

1. Open https://github.com/DADADADA1111332/OperationFrontier
2. Go to **Settings > Actions > Runners > New self-hosted runner**.
3. Select **Windows** and **x64**.
4. Follow the commands shown on that GitHub page in an elevated PowerShell window. Use the temporary token directly on your PC; do not paste it into chat or commit it to the repository.
5. During configuration, add the custom label `unreal-engine-5-8`. The existing `unreal-engine-5-5` label may remain; it is not used by the updated workflow.
6. Install the runner as a Windows service if offered, then verify its status is **Idle/Online**.

The updated package workflow targets these labels: `self-hosted`, `Windows`, `X64`, and `unreal-engine-5-8`.

## 4. Build the game

1. Keep the PC on and confirm the runner is online.
2. Open the repository's **Actions** tab.
3. Select **Package Windows (UE 5.8)**.
4. Choose **Run workflow** on branch `main`.
5. When the run finishes, open the run summary and download the `OperationFrontier-Windows` artifact.

The workflow uses `E:\Epic Games\UE_5.8` by default. If UE is installed elsewhere, set the runner machine environment variable `UE_5_8_ROOT` to the engine root directory (the directory containing `Engine\Build\BatchFiles\RunUAT.bat`), then restart the runner service.

## Security and cost notes

- This setup does not require SpeedrunCI or a paid cloud build service. It uses your PC's electricity, internet connection, and storage.
- Do not add a `pull_request` trigger that executes untrusted fork code on this self-hosted runner. Keep the packaging workflow manually dispatched unless you have reviewed and secured the workflow.
- A successful package job proves that the build/cook/package pipeline completed; it does not replace in-game playtesting on the target PC.

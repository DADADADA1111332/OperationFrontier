# Windows 11 self-hosted build runner (UE 5.5)

This is the zero-subscription build path for OperationFrontier. GitHub Actions schedules the job; your Windows PC performs the Unreal Engine build locally. Your PC must be powered on and the runner process/service must be online when you start a package workflow.

## 1. Install Unreal Engine 5.5

1. Install the Epic Games Launcher from https://www.unrealengine.com/download and sign in with an Epic account.
2. Open **Unreal Engine > Library**.
3. Add an engine version, open the version selector, and choose **5.5** (install the latest available 5.5 patch).
4. Install to the default path: `C:\Program Files\Epic Games\UE_5.5`.
5. Keep the Windows platform components enabled. The package workflow expects Win64 support.

Epic's Launcher supports installing older engine versions from the Library version selector: https://dev.epicgames.com/documentation/en-us/unreal-engine/install-unreal-engine

## 2. Install the C++ toolchain

Install **Visual Studio 2022 Community** (free for individual developers) from https://visualstudio.microsoft.com/vs/community/.

In Visual Studio Installer, select:
- **Game development with C++**
- **Desktop development with C++**
- MSVC v143 x64/x86 build tools
- Windows 11 SDK 10.0.22621.0 or newer
- .NET 8.0 (if offered as an individual component)

UE 5.5 release notes specify Visual Studio 2022 17.10 or newer and Windows SDK 10.0.22621.0 or newer for Windows development. Restart Windows after installation if the installer requests it.

## 3. Register this PC as a GitHub Actions runner

1. Open https://github.com/DADADADA1111332/OperationFrontier
2. Go to **Settings > Actions > Runners > New self-hosted runner**.
3. Select **Windows** and **x64**.
4. Follow the commands shown on that GitHub page in an elevated PowerShell window. Use the temporary token directly on your PC; do not paste it into chat or commit it to the repository.
5. During configuration, add the custom label `unreal-engine-5-5`. If you did not add it during setup, add it to the runner from the repository's Runners settings page.
6. Install the runner as a Windows service if offered, then verify its status is **Idle/Online**.

The repository workflow targets these labels: `self-hosted`, `Windows`, `X64`, and `unreal-engine-5-5`.

## 4. Build the game

1. Keep the PC on and confirm the runner is online.
2. Open the repository's **Actions** tab.
3. Select **Package Windows (UE 5.5)**.
4. Choose **Run workflow** on branch `main`.
5. When the run finishes, open the run summary and download the `OperationFrontier-Windows` artifact.

The workflow uses `C:\Program Files\Epic Games\UE_5.5` by default. If UE is installed elsewhere, set the runner machine environment variable `UE_5_5_ROOT` to the engine root directory (the directory containing `Engine\Build\BatchFiles\RunUAT.bat`), then restart the runner service.

## Security and cost notes

- This setup does not require SpeedrunCI or a paid cloud build service. It uses your PC's electricity, internet connection, and storage.
- Do not add a `pull_request` trigger that executes untrusted fork code on this self-hosted runner. Keep the packaging workflow manually dispatched unless you have reviewed and secured the workflow.
- A successful package job proves that the build/cook/package pipeline completed; it does not replace in-game playtesting on the target PC.

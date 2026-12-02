# OPERATION: FRONTIER

Original single-player tactical extraction shooter prototype built with Unreal Engine 5.

## Project status

This repository is the source project scaffold, not a finished game or installer yet.

- Engine target: Unreal Engine 5.5 (C++)
- Platform target: Windows 64-bit
- Game loop target: deploy, scavenge, survive, extract, expand the stash
- Art direction: original industrial-borderland setting; no copied proprietary game assets

## Open in Unreal Engine

1. Install Unreal Engine 5.5 and a compatible Visual Studio C++ toolchain.
2. Clone this repository.
3. Right-click `OperationFrontier.uproject` and generate IDE project files.
4. Open the project and allow Unreal Build Tool to compile the C++ module.

## Build automation

GitHub Actions can validate repository structure on a hosted Windows runner. A real Unreal package build requires a Windows runner with the Unreal Engine installed and licensed/configured. The hosted GitHub Windows image does not include UE5. The packaging workflow is therefore prepared for a dedicated self-hosted runner labelled `UE5`; no such runner is connected yet.

## Current milestone

Milestone 0: repository and Unreal C++ project skeleton. Gameplay systems, content assets, map, automated play tests, and packaged build are not yet complete.

# GrandTerrain — LeviLamina client prototype

GrandTerrain is an original procedural-terrain project for Minecraft Bedrock 1.26.20.4 and LeviLamina 26.20.x on Windows x64.

This project does not use Big Globe Java source, data files, or assets. It is an independent design based on broad terrain-generation ideas.

## Current terrain model

The native C++ sampler combines deterministic multi-scale noise into:

- broad continental landmasses and deep ocean basins
- sloping continental shelves near coasts
- warped, broken mountain belts
- elevated plateaus, lowlands, and small surface variation

The height sampler is currently standalone. The LeviLamina DLL lifecycle loads, but no Bedrock chunk-generation hook is connected, so this prototype does not change worlds yet.

## Build source only

This folder intentionally does not contain `manifest.json` or a DLL. Do not import this source folder or its ZIP into LeviLauncher.

The GitHub Actions workflow builds the Windows x64 client DLL, verifies its manifest entry and required LeviLamina memory export, then creates `GrandTerrain_Client_26.20.x_Windows_x64.zip`. Import only that generated artifact after the workflow succeeds.

1. Upload the contents of this folder to the root of a GitHub repository, including `.github/workflows`.
2. Open **Actions → Build GrandTerrain client mod → Run workflow**.
3. Download the artifact named `GrandTerrain_Client_26.20.x_Windows_x64` after a successful run.

## Status

- Original standalone terrain sampler: implemented in `src/noise.cpp` and `src/terrain.cpp`.
- LeviLamina client mod lifecycle: present.
- Bedrock chunk-generation integration: not implemented.
- In-game terrain changes: not available yet.
- Windows DLL build and LeviLauncher import: not verified for this project copy.

The next milestone is to confirm a safe, supported path for changing locally generated chunks in the 26.20.x client. A successful DLL build alone will not mean the terrain generator is active.

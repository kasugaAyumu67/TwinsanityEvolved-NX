# Crash Twinsanity -- Nintendo Switch port

Plan: NRO first (homebrew, run from the SD card), then NSP.

- **Milestone 0 (this folder):** libnx hello app named "Crash Twinsanity" with the 256x256 icon. Proves the toolchain, the
  icon and the packaging in GitHub Actions.
- **Milestone 1:** platform layer `engine/engine/platform/switch/` (mirrors `platform/vita/`): clock, threads, files, fibers.
  The AArch64 fiber assembly already exists for the other ARM64 lanes.
- **Milestone 2:** graphics. Switch has no native OpenGL; choose between deko3d and a GL/GLES path (decision pending).
- **Milestone 3:** the engine runs the game from the disc image on the SD card.
- **Milestone 4:** NSP packaging.

The user supplies their own disc image; the repository contains no game data.

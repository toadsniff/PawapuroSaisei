# PawapuroSaisei 6 • First inning

**A private developer preview for the Japanese N64 revision 0 cartridge.** The native Linux x64 test went from boot to a one-player exhibition, reached the batter, swung and displayed pitch calls. The test stops after 2,440 graphics submissions. A Windows x64 executable was cross-linked and inspected. It still needs its first Windows launch.

This archive is source and evidence only. No cartridge image, generated game source, save, binary, music, artwork or third-party checkout is included. Build privately and keep all generated material local. Do not publish the build directory or executable. Review the backend and license notes in docs/Engineering.md before considering a release.

## Shortest Windows test path

Extract to a **new** directory, for example `analysis\automation_station\PP6-FirstInning` under the project. Nothing replaces the existing project. The Windows build step uses WSL with a Linux x64 developer environment. Only the build computer needs the development tools. This is an experimental build workflow. The PowerShell launcher and Windows runtime have not been executed here.

1. In the default WSL Linux distribution, have Bash, Python 3.10+, pip, curl, GNU tar, CMake 3.20+, Ninja and GCC/G++ with C++20 installed. Debian 13 with GCC 14 was used on the Linux side. For an existing Debian environment the packages are `build-essential cmake ninja-build python3 python3-pip curl ca-certificates`. The script uses Zig 0.14.1 on PATH or installs that pinned tool in the new private build folder with pip. Internet access is needed for the first build. The input image stays local.
2. From the extracted directory in Windows PowerShell, run the following and select your own unmodified game 6 .z64 when prompted.

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\scripts\Build-Preview.ps1
```

3. Run `scripts\Demo.cmd` for the scripted exhibition. Select the same image and leave the controls alone. The window should close at task 2,440. Look for DONE at the end of the new log under `private\`. A STOP line identifies the first blocked path. A missing DONE, a crash or an early close is not a successful test.
4. Open `win\PP6-Diagnostic.exe` directly for manual input. The Windows picker verifies the file size and SHA-256. No additional SDL DLL is expected. Manual runs have a 10,000-submission safety cutoff. Some menu choices and later gameplay will hit unimplemented paths. The manual route is untested.

| Keyboard | N64 input |
|---|---|
| Enter | Start |
| Arrow keys | D-pad |
| Z / X | A / B |
| WASD | Analog stick, digital extremes |
| C | Z trigger |
| Q / E | L / R |
| I / J / K / L | C buttons |
| Escape | Close the preview |

The installer, physical gamepads, audio output, persistent saves and translation are outside this diagnostic build. No result here establishes a complete inning, complete match, frame rate or release compatibility.

## Linux reproduction

Use a fresh, private working directory containing this archive. Supply the image path as an absolute local path. The fixed input is NP6J revision 0, 16 MiB, SHA-256 `a1bfce91126b3792567a1d1a66c40e08e7eabc3d0ccce2920253118d9ac0be8f`.

```bash
export ROM="/absolute/path/to/game6.z64"
bash kit/tools.sh
bash kit/build.sh "$ROM"
python3 kit/run.py "$ROM" exhibition
python3 kit/run.py "$ROM" take
```

For the Linux window, install SDL2 development headers and pkg-config, then run `(cd test && PP6_SDL=1 bash ../kit/link.sh)` before `python3 kit/run.py "$ROM" manual`. For an automatic visible run use `python3 kit/run.py "$ROM" exhibition --view`. The tested SDL run used the dummy video driver and exercised texture presentation with scripted controls. A live desktop and physical keyboard have not been tested. `PP6_INC` can point at a Debian x86_64 include tree instead of pkg-config.

For the reference CPU, add make, SDL2, libpng, minizip and zlib development packages and pkg-config. Run from a directory without spaces. This modifies only the extracted reference copy. Use a fresh copy for the first command.

```bash
bash kit/reference.sh
python3 kit/run.py "$ROM" exhibition --reference
```

Each run prints a new ID. Under `private/<ID>` the driver records raw buffers, output and a run.json. Use `python3 kit/compare.py private/ID1 private/ID2 --require 32 840 900 1440` with the two actual paths. Output covers every matching task index. The selected indices must be byte-identical. To view slot zero, run `python3 kit/frame.py private/ID1/render1950.bin` with the actual path. For the Windows cross-link from Linux use `python3 kit/win.py` after the native build, with Zig 0.14.1 on PATH or ZIG pointing at the compiler. This produces `win/PP6-Diagnostic.exe` locally.

## Safekeeping

The launcher prints the independent WSL build folder. It retains private inputs derived from the cartridge, including generated C code. Never commit it. The launcher refuses an existing win folder. Build alongside the old project and keep each new test in its own folder. To roll back, archive any desired reports, then remove only this extracted copy and its newly created private build folder. No save file or Windows installation directory is required. No canonical workbook, runtime checkout, Git branch, remote, KB or installer was updated.

Read docs/Engineering.md for limitations and reports/testing/Run_Ledger.csv for evidence. Check this archive before building with `python3 scripts/audit.py`.

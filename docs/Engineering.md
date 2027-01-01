# First-inning engineering checkpoint • 1 January 2027

## Measured boundaries

| Run suffix | Observation |
|---|---|
| 2a279083 | 32 software-rendered graphics submissions. All three packed buffers match the pure MIPS interpreter. |
| 4d07bc81 | Dynamic lookup failed at 0x80103F88 after 44 submissions. |
| a23e5798 and 4a27dbec | Controller Pak initialization and accessory detection stopped at 68 and 69. |
| 7bf5f879, e1924ca8 and 46eb9a48 | Title accepted Start. The next bank reused addresses, missing calls at 0x8015B950 and 0x80142FF0. |
| 306b0568 | D-pad moved to Pennant and back to Exhibition. A opened player selection. First failure at 0x801F1034 near team selection. |
| 06fbae14 | First inning at Seibu Dome. Guard at 0x801293D0 after 1,987 submissions. |
| 8c524089 | Full 2,440-task script. A swing appeared at 1,950, a 109 km/h ball at 2,160 and a 138 km/h strike at 2,440. |
| 015e3da2 | Freshly built dependencies and SDL dummy presentation. 2,440 submissions and exit zero. |
| 4d5d0411 | Ending scripted input at 1,736 left the pregame presentation on screen. This did not test batting. |
| 09d9f4d4 | Adding the 1,793 press skipped the presentation. No later A presses. Batter held the bat back at 1,950. |
| bf00b200 | Final Linux relink with SDL dummy. Completed 2,440. The pitcher changed relative to previous runs. |
| 348714ce and b2699a37 | Fresh reference and native opening comparison. Equal at 32. Invalid input rejected with exit 1 before launch in a separate check. |

The bat comparison uses redacted metadata in reports/testing/captures.json. Slot zero is decoded from the three 320 × 240 RGBA5551 buffers after task 1,950. The swing sample is identical in runs 8c524089 and 015e3da2. On the same binary, 015e3da2 and 09d9f4d4 matched at 1,860 and 1,890, diverged at 1,920, 1,950, 1,980, 2,040 and 2,070, and matched again from 2,100 through the cutoff. Viewer mode also differed. This is evidence of game input response. A human did not play this build.

## Confidence and limits

The final native run matched 25 of 84 sampled three-buffer sets against the separate interpreter, including 32, 840, 900 and 1,440. Each comparison covers 460,800 raw bytes. See final-vs-reference.json for every match and mismatch. Animations, timing and the chosen pitcher vary. The cause has not been isolated. The first two complete native runs matched 59 of 84 samples including every sampled on-field buffer. The later pitcher difference shows that this is not guaranteed. The renderer and sound-task backends are shared between the reference CPU and native CPU. No cycle accuracy, full graphics equivalence, sound playback, save persistence, real-time performance or finished game is claimed.

## Shortcut and integration decisions

* N64Recomp at 598ce2080004a5672d604dceadbda436045307b7 translates selected MIPS functions to C. In a private source copy only, kit/translator.sh changes the unresolved JAL result in src/recompilation.cpp to the existing indirect-lookup route. Unresolved calls terminate with a diagnostic. For 0x801EE038 the static branch still requires resolution if taken. The new evidence does not establish its execution or merge the earlier 108-function closure.
* N64ModernRuntime at e4342ae030a9d94aa97a81aafd3368ed7daa74df supplies ultramodern and selected librecomp wrappers. The custom host sets f_odd for the entry and each thread, installs callbacks and checks transfers. This exercises the initialization correction on a longer run. It does not establish that the original project's context was faulty. Timing, cache and interrupt-mask behavior follow the high-level runtime. The prior low-level CP0, TLB and exception experiments remain separate.
* The first game-issued transfer loads 484,672 bytes from ROM 0x315B0 at 0x80103E40. The game then reuses 0x801ED730 for title, menu and gameplay. Verified source offsets are 0x250500, 0x2358C0 and 0x18A880. The host selects the bank only after checking the transfer bytes. Unknown banks, missing functions and unsupported operations fail explicitly. Some direct cross-section calls are resolved statically by the tool. Wider route coverage and stale-bank checks remain open.
* The reference logger clears address coverage when a bank loads. Trace-derived inputs plus reviewed additions are stored as addresses in kit/targets.json. Four rounds of direct-call discovery added 512 candidate targets. Input metadata totals 1,752 selected functions before tool-generated statics, runtime wrappers and guards. This count is not an execution metric. To regenerate in a separate fresh test folder run `python3 ../kit/gen.py "$ROM" ../private/REFERENCE_ID` after the reference has run. No emulator is used as the native CPU.
* A standard controller with no accessory is intentional. Checked reference return values for the four no-Pak probes were 1. Its accessory mask was empty. The host models this restricted case only. SRAM starts with 32 KiB of 0xFF, checks read/write transfers and discards all state on exit. Neither the save worker nor a real save path is enabled.
* Mupen64Plus RSP HLE processes the sound tasks in memory without audio playback or recorded audio. Cxd4 executes the graphics microcode and angrylion-rdp-plus rasterizes in software. Cxd4 is built with an explicit 8 MiB memory bound and configuration file loading disabled. This path was chosen for a host without a GPU. RT64 has not been integrated.
* Windows uses GDI presentation and a local Unicode file picker. Zig cross-compiled 96 objects and linked a PE32+ console application. The Windows build omits unused disk-saving functions and routes the input and PI checks at compile time. The imports are listed in reports/builds/windows.json. The required OS is a modern 64-bit Windows system. Windows execution, manual keyboard behavior, the WSL launcher and its PowerShell 5.1 parsing are untested. Wine failed its separate command preflight, and the display server could not open its local sockets. No Windows execution of the game occurred.

## Provenance and release work

`kit/pins.json` records all 11 GitHub sources with commit and verified archive SHA-256. Each dependency is fetched during the private build only. Review upstream license texts before distribution, especially N64Recomp LICENSE, N64ModernRuntime COPYING, Mupen64Plus core and RSP HLE LICENSES, cxd4 COPYING and angrylion-rdp-plus MAME License.txt. Treat the software renderer as private diagnostic infrastructure. There is no clearance here for redistribution of a linked binary or cartridge-derived content.

The supplied controller archive passed its existing offline consistency audit for 45 files, 25 records, 1,961 states per port configuration and 26 injected fault cases. That is a document and hash check. This high-level branch does not replace the timing evidence or revalidate its low-level behavior.

The feature matrix copy SHA-256 was 685f084d7d09cb7bca83ffd06c13d242f866ad28aeb3e143bb56a0c67ed9b03b. P06, P08, P10, P12 and P13 have new partial evidence. P07 remains separate, and P09 still requires hardware-fidelity review. No spreadsheet rows have been promoted. The workspace has no canonical Git checkout or accessible X drive. The run ledger includes the surviving native execution records, selected reference results and original failures. Intermediate reference experiments without full provenance are not retroactively presented as audited passes. Archive hashes identify the kit. Individual development run hashes identify the binaries used and may differ across builds.

## Next work

1. Test the generated Windows x64 preview on a Windows desktop. Record the first failing log line or a 2,440-task completion, plus keyboard and display behavior.
2. Hold input timing fixed and trace the first differing team choice and subsequent pitcher state. Compare at menu transitions before diagnosing rasterization.
3. Test contact, fielding, baserunning and a complete half-inning. Expand only the required bank mappings. Avoid shipping the diagnostic renderer, raw traces or volatile save setup.

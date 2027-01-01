# PawapuroSaisei 6

Private development repository for ROM-supplied N64 recompilation research.

## Current checkpoint — First inning (2027-01-01)

- Linux x64 native diagnostic execution reached scripted exhibition batting and pitch calls (2,440 graphics submissions).
- Windows x64 diagnostic executable was cross-linked and inspected; Windows execution has not yet been tested.
- This is not a completed inning, full match, release build, or end-user installer. Audio playback, persistent saves, translation, and hardware-accelerated rendering are not verified.

## Start here

- [Build and testing instructions](START_HERE.md)
- [Engineering notes, limitations and next steps](docs/Engineering.md)
- [Run ledger](reports/testing/Run_Ledger.csv)
- [Pinned upstream dependencies](kit/pins.json)

Run `python3 scripts/audit.py` to verify the original checkpoint's 69-file manifest and evidence records.

Only developer tooling, configuration, and textual test evidence are tracked. No cartridge image, generated game source, binary, save, music, or artwork is included. Private local inputs and build outputs must not be committed. Upstream dependencies are not vendored, and redistribution of linked binaries is not cleared.

The original checkpoint archive is retained separately. The immediate next step is the first Windows execution test, followed by controlled gameplay coverage and release-compatible runtime work.

# Local development on Windows

## Current setup (2026-12-27)

This checkout follows draft PR #1, branch `codex/baseline-build-and-roadmap`,
starting at `873f3d9fb9a390c35729f3dea047809c7a4ef782`.
The working local environment uses portable MSYS2 without requiring a restart:

- MSYS2 under `build/local-env/msys64` (ignored by Git).
- xPack ARM GCC 13.2.1-1.1 under `C:\BuildTools\SoulGoldRedux\arm-gcc-13.2.1`.
  Its executable path must not contain spaces: GCC resolves short paths and
  substituted drives back to the original path, breaking this project's direct
  `cc1` invocation and library-directory calculations.
- libpng 1.6.48 built for both MSYS (`/usr/local`) and native Windows
  (`/opt/png1648`), plus MSYS make, Python, pkgconf, GCC and Git.
- Native Windows host tools built with UCRT GCC, using the matching static
  libpng 1.6.48 for graphics conversion. Hydra/patchelf use MSYS GCC.
- Official Windows Poryscript 3.6.0 at `tools/poryscript/poryscript.exe` (ignored).
- The bundled Windows test emulator needs libepoxy and libwinpthread on PATH;
  these are installed in MSYS2's UCRT64/MINGW64 directories.

From PowerShell in the repository:

```powershell
.\tools\build-local.ps1
.\tools\build-local.ps1 -MakeArgs @('check', 'TESTS=Magikarp sale')
.\tools\build-local.ps1 -MakeArgs @('check', 'TESTS=Innate unlock:')
.\tools\build-local.ps1 -MakeArgs @('check')
.\tools\build-local.ps1 -MakeArgs @('check-all')
```

The launcher defaults to eight jobs; override with `-Jobs 12`. It sets PATH only
for the child process and preserves the caller's environment. `-ArmToolchain`
can select another ARM GCC installation. Do not run multiple builds against the
same output directories.

The source fixes required for this Windows setup are a Linux-only guard around
Hydra's `prctl` header/call, static summary buffers to avoid its Windows stack
overflow, portable pipe EOF/drain handling, CRLF normalization plus binary input
mode in trainerproc, and linker response files to avoid Windows' command-line
length limit. Trainer input handling is covered by `tools/test_trainerproc.py` using real ARM
preprocessor output through both stdin and files. Native executables and package
caches remain local.

The unmodified-gameplay build is byte-identical to the documented Linux baseline:
SHA-256 `45169f7a6917aef02f4d64e96e9ac5fbfce149fc166b61399bf5a1686db1f1c7`.
The padded file is 33,554,432 bytes; linked ROM is 31,979,952 bytes, EWRAM 255,556
bytes and IWRAM 24,148 bytes. The production response file contains 41,600 bytes
of object paths, exceeding Windows' native command-line limit.

## Optional WSL environment

WSL, Virtual Machine Platform and Ubuntu were also installed with
`wsl --install -d Ubuntu --no-launch`. Windows must restart before WSL works;
that does not block the native environment above. After restart, open Ubuntu and
finish its username/password initialization. Prefer a fresh Linux-filesystem
checkout under WSL2:

```bash
mkdir -p ~/src
git clone --branch codex/baseline-build-and-roadmap https://github.com/shapescape/soulgold-redux.git ~/src/soulgold-redux
cd ~/src/soulgold-redux
bash tools/setup-ubuntu.sh
make -j"$(nproc)" -O all
make -j"$(nproc)" check TESTS='Magikarp sale'
make -j"$(nproc)" check
```

The fresh Linux clone avoids Windows line-ending conversion. Do not reuse an
existing Linux build directory without first checking its edits.
Record `arm-none-eabi-gcc --version`, libpng package version, ROM SHA-256 and
linker memory usage. Ubuntu's packaged compiler is not pinned to the prior xPack
13.2.1 baseline, so a different ROM hash alone does not establish a regression.

## Baseline failure investigation

[CI run 51960169036](https://github.com/shapescape/soulgold-redux/actions/runs/51960169036)
built the ROM successfully and passed documentation validation. Shard 0 reported
1,793 passes, two unexpected failures, five known failures, eight failed
assumptions, 194 TODOs and seven expected failures. The remaining shards were
not executed. This supersedes the earlier local count recorded in TASKS.md.

- `test/magikarp_sale.c:152`: the sale returned the expected level-100 success
  code, but the supposedly empty party slot contained species 984.
- `test/magikarp_sale.c:168`: a boxed sale left a party count of two instead of one.

`test/test_runner.c` clears save blocks in `STATE_ASSIGN_TEST`, but does not
clear `gPlayerParty`. Function-test setup only resets configuration/RNG/runner
state. The sale fixtures created slots 0/1 without clearing later slots.
`CompactPartySlots` correctly scans all six slots and preserves later occupants;
`CalculatePlayerPartyCount` then includes those occupants. This explains both
observed failures and their dependence on which tests share an emulator process.

The local fix explicitly resets the party at the start of each sale test and
adds a case checking preservation/compaction of a deliberately occupied last
slot. It changes no game code. Runtime verification is recorded in TASKS.md.
Run both the prefix-filtered tests and the full suite: isolated passes alone do
not establish that cross-test contamination is resolved.

`make check` now records a failed shard, continues through the other shards, and
returns failure at the end if any shard failed. Preparation errors still stop
the command immediately. It reapplies `TESTS` to each headless copy on every run,
so a cached ELF cannot silently retain a previous focused filter. Four tests in
`tools/test_build_check.py` exercise the actual Makefile recipe with mock runners.
Capture each shard summary separately.

## Remaining baseline acceptance

After automated tests, boot the production ROM in mGBA and check new game,
overworld entry, save/load and one single battle. Record emulator version and
observed results. Keep ROMs and saves local. BPS delivery still requires the exact
private base ROM and trusted runner described in PATCHING.md.

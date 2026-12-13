# Windows x64 builds

**Accepted for downstream development — pristine Debug x64 build successful; Release qualification pending due to memory exhaustion.** Use Debug x64 for implementation and manual acceptance, and reserve Release x64 for distribution qualification. [B01 evidence and executable digest](UPSTREAM_QUALIFICATION.md)

## Incremental Debug x64

The configured solution is `H:\TBuild\tdesktop\out\Telegram.slnx`. Select Debug and x64 and build the Telegram target at the agreed manual checkpoint. Preserve the source path, `out`, `H:\TBuild\Libraries\win64` and `H:\TBuild\ThirdParty`. Use the existing configuration unless a source change requires regeneration. A normal incremental build can reuse the PCH and objects even though the generated project disables incremental linking. Record the successful link, target path, architecture, version, SHA-256 and manual acceptance result. Follow the [manual execution policy](DEVELOPMENT.md#manual-execution-policy).

## B02 manual incremental Debug build

**Awaiting manual execution.** The canonical checkout is `H:\TBuild\tdesktop`, physically `N:\TBuild\tdesktop`. Local `build/b02` points to the downstream revision recorded in the machine-specific script. The `build/upstream-7.5.3` branch preserves B01. Use the existing solution, prepared dependencies, cache, Debug objects and PCH. The port uses existing translation units and the configured language-generation rule.

1. Close Visual Studio and the checkout’s Telegram executable. Open **Command Prompt as administrator** on this workstation. The AppLocker test for this stage selected the Administrators script rule. Routine Codex work remains non-elevated. If Windows denies a stage, retain the diagnostic and stop for policy review.
2. Run the following in that prompt. The script initializes VS 2026 x64/v143, verifies the exact branch and commit, gitlinks, Qt/Rust files, Debug project and updater definition, checks output locks and records disk, RAM and commit capacity. It then builds the Telegram target and its required dependencies with a single MSBuild job and compiler worker.

   ```cmd
   call "H:\TBuild\tdesktop\out\B02\manual-stage-B02-build-debug.cmd"
   ```

3. The console prints the attempt-specific diagnostic path. `out\B02\latest-attempt.txt` holds the directory name. Read `out\B02\<attempt>\manual-stage-B02-diagnostics.txt` for timestamps, configuration, build output, exit code, elapsed time and completion status. The user may close Codex while the script runs.
4. Success requires build exit 0, `STATUS: SUCCESS` and metadata for `out\Debug\Telegram.exe` showing AMD64, file version `7.5.3.0` and a SHA-256 distinct from B01. Record the new digest and the source commit. An executable left by a failed build does not qualify B02.
5. After the user reports completion, a new session reads the latest attempt, compares HEAD and the binary with the log, and records the result. Retain the logs on failure. Diagnose the first compiler/linker error or locked path before scheduling another manual attempt. The [runtime checklist](TESTING.md#b02-restored-customizations) follows successful compilation.

## Future Release qualification

The manual Release wrapper requested two MSBuild jobs (`--parallel 2`), `CL_MPCount=2` and two Cargo jobs. The generated Debug and Release projects enable MSVC multiprocess compilation (`/MP`). The IDE's effective concurrency during the two Debug attempts is unknown. Release uses `/O2 /Ob2 /DNDEBUG`, static multithreaded CRT, `/Z7`, reference elimination, PDB generation with `/PDBPAGESIZE:8192` and `/INCREMENTAL:NO`. The generated project prefers x64 tools. The special target is empty, the LTO option is conditional on a special target, and the generated Telegram Release settings do not request `/GL` or `/LTCG`.

For a separately authorized manual attempt, use an idle workstation and the existing Release objects. Verify x64 host tools and capture physical memory, commit headroom, pagefile allocation, C: and N: free space before the build and around linking. Set one MSBuild project at a time (`--parallel 1`), one compiler process (`/p:CL_MPCount=1`) and one Cargo job if needed. Keep LTO disabled. Serialization can reduce overlapping compiler/PCH allocations. A single final linker can still exhaust available memory. If it does, review measured peak commit and consider an adequately provisioned x64 build host or an administrator-reviewed capacity plan before another attempt. [Microsoft's C3859 guidance](https://learn.microsoft.com/en-us/cpp/error-messages/compiler-errors-2/compiler-error-c3859?view=msvc-170)

Prepare a new attempt-specific checkpoint under the manual policy. The historical `05-build-release.cmd` has single-attempt guards. Capture a successful Release-specific linker invocation, exit code 0, output timestamp, metadata and digest before accepting a Release binary.

## Legacy Windows x64 build

This is the environment behind the Task 001 audit. These details document the historical 6.7.5 family. Qualifying another upstream version requires a separate build checkpoint.

| Component | Legacy observation |
|---|---|
| Paths | `H:\TBuild` links to `N:\TBuild`. Use the H: workspace in commands. The actual output is the ordinary directory `H:\TBuild\tdesktop\out` on N:. The reported historical C: output link does not describe this checkout. |
| Inputs | `H:\TBuild\Libraries\win64` contained prepared Qt 5.15.18, FFmpeg and OpenSSL dependencies. Legacy build tools lived in `H:\TBuild\ThirdParty`. All 35 recursive source pins appear in [the audit](LEGACY_AUDIT.md). |
| Generator | CMake 4.2.3, Visual Studio 18 2026 Community, x64, v143, Windows SDK 10.0.26100.0. Generated solution `out/Telegram.slnx`. |
| Compiler | MSVC tools directory 14.44.35207, cached compiler 19.44.35225.0. The installed compiler checked during Task 001 reported 19.44.35230.0. |
| Configuration | Multi-config generator. Release used `/O2 /Ob2 /DNDEBUG` and the multithreaded static CRT. Packaged dependencies and API test mode were off. Special target was empty. |
| Reference | `out/Release/Telegram.exe`, AMD64, version 6.7.5.0, unsigned, 208,220,160 bytes. Previously preserved at `H:\TBuild\legacy\6.7.5\Telegram.exe`. SHA-256 `9A2CFEB9DE9F86EA3D298CE616CAAF1A588D17DDAE2C85458DE327402F1E58A0`. |

### Historical procedure

The studio used a recursive upstream clone and prepared dependencies from the build root. The matching upstream procedure initializes the VS 18 Community x64 Native Tools environment using `vcvars64.bat -vcvars_ver=14.44` and runs `tdesktop\Telegram\build\prepare\win.bat` from the build root. It runs `configure.bat x64` from `tdesktop\Telegram` with private CMake definitions for `TDESKTOP_API_ID` and `TDESKTOP_API_HASH`, then builds the Telegram target in the generated solution. This reconstruction combines the user-reported procedure with cache, project and binary evidence. The exact command transcript and complete compiler inputs are unavailable. [Upstream instructions at this checkout](../building-win.md)

Preserve the effective `DESKTOP_APP_DISABLE_AUTOUPDATE=ON` setting. The legacy generated project defined `TDESKTOP_DISABLE_AUTOUPDATE`. Record the effective setting again when qualifying a future build.

Before retiring the legacy cache, both values were verified against the ignored B01 preload. Keep private configuration, generated build products and logs local. The downstream convention for future local credential input is `.t-telegram-local/build-credentials.cmake`. No credential file is provided. Review embedded credentials separately before distributing any binary. Task 002 used static metadata and hashing only. Reproducibility from the recovered source has not been established.

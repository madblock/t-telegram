# Windows x64 builds

**Accepted for downstream development — pristine Debug x64 build successful; Release qualification pending due to memory exhaustion.** Use Debug x64 for implementation and manual acceptance, and reserve Release x64 for distribution qualification. [B01 evidence and executable digest](UPSTREAM_QUALIFICATION.md)

## Incremental Debug x64

Open the configured solution at `H:\TBuild\tdesktop\out\Telegram.slnx` in Visual Studio, select **Debug | x64**, and build the **Telegram** project. The output is `out\Debug\Telegram.exe`. Reuse the existing solution, dependencies and intermediate files. [Manual build policy](DEVELOPMENT.md#manual-execution-policy)

## B02 manual incremental Debug build

The user built B02 successfully in Visual Studio. The final Debug x64 invocation took **06:39.437**. Visual Studio reported 16 succeeded, 0 failed, 45 up-to-date and 0 skipped. The user copied the executable to `C:\PROGRAMS\T-Telegram\Telegram.exe` and confirmed normal startup with the existing profile.

The user subsequently compiled and tested the corrected Debug x64 build and accepted all five legacy customizations. [B02 acceptance](TESTING.md#b02-restored-customizations)

## Future Release qualification

Use the [offline Release linking procedure](OFFLINE_LINKING.md) to link existing compiled objects on a higher-memory Windows workstation.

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

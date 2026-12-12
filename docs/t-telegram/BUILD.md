# Windows x64 builds

The pinned 7.5.3 source is available locally. B01 is blocked at Windows dependency preparation by AppLocker. The 6.7.5 configuration and application outputs have been retired. The private B01 credential preload is independent of the old cache. [B01 upstream qualification and resumption](UPSTREAM_QUALIFICATION.md)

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

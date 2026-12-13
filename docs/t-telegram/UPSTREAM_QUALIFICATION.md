# B01 · Telegram Desktop 7.5.3 for Windows x64

**Accepted for downstream development — pristine Debug x64 build successful; Release qualification pending due to memory exhaustion.** The owner accepted this baseline on December 13, 2026.

## Manual qualification evidence

The owner ran the five scripts in an elevated Command Prompt. Local stage 01 and 02 diagnostics record successful protection and x64 environment checks. Stage 03 returned 0 after 10 h 06 min of dependency preparation. Stage 04 returned 0 after 69 seconds and generated the multi-configuration solution.

| Application build attempt | Outcome and evidence |
|---|---|
| 1 · Release x64, script | Archived stage 05 diagnostics and compiler output record C1060, C3859 and C1076. A PCH diagnostic includes Windows error 1455, insufficient paging-file capacity. Stage window 09:47:58–12:04:54 Moscow time, exit 1. |
| 2 · Release x64, script | Current stage 05 diagnostics and linker output record LNK1102 while linking Telegram. Build command 12:16:29–13:10:06, exit 1. Two intervening preflight refusals stopped before compilation. |
| 3 · Debug x64, Visual Studio | The owner reports a heap-space failure. A complete IDE transcript, exact error code and duration for this attempt are unavailable. |
| 4 · Debug x64, Visual Studio | The Debug project log records the import library, export object, executable and ANGLE DLL copy. The owner reports 16 succeeded, 0 failed, 45 up-to-date and 0 skipped, finishing at 14:37 in 09:19.924. |

The final invocation took 9 minutes 19.924 seconds. Earlier attempts contributed incremental outputs. Total application compilation time is unknown. The owner launched the executable and confirmed it worked and displayed 7.5.3. Task 003B verified the file offline.

| Debug executable | Locally verified value |
|---|---|
| Path | `H:\TBuild\tdesktop\out\Debug\Telegram.exe`, physically on N: |
| PE and resources | AMD64 machine `0x8664`, Telegram Desktop, file and product version `7.5.3.0`, unsigned |
| Size and last write | 631,051,776 bytes, December 13, 2026 at 11:37:20 UTC |
| SHA-256 | `2534874DB2D4D0356E61DC9CBA3C1A14F0DC8F9E0619E19C5445DA7BCA772889` |

The owner temporarily copied the Debug executable into `out/Release` and later deleted the copy. Its size, timestamp and digest matched Debug when inspected. A subsequent check confirmed `out/Release/Telegram.exe` was absent. The Release target retains an `unsuccessfulbuild` marker. Its project log also contains MSB4018 and a managed `OutOfMemoryException` in the Link task. That log has a later timestamp than the second script run and cannot establish the configuration of an entire IDE invocation.

**Dependencies and configuration.** Installed Qt 6.12.1 includes Qt6Core.lib and the Qt CMake package under `Libraries/win64/Qt-6.12.1`. The installed Rust manifest records rustc 1.96.1 (31fca3adb). The preparation log names the `x86_64-win7-windows-msvc` library target and `Libraries/win64/tdesktop_rust/out/lib/tdesktop_rust.lib` is 22,226,586 bytes. The configure log, cache, generated project and Debug build-state file identify VS 18 2026 Community, v143, x64-hosted MSVC 19.44.35230.0 (tools directory 14.44.35207), SDK 10.0.26100.0 and CMake 4.3.1-msvc1. Configuration found Python 3.11.6. `DESKTOP_APP_DISABLE_AUTOUPDATE:BOOL=ON` is cached and both Debug and Release define `TDESKTOP_DISABLE_AUTOUPDATE`.

**Incremental workspace.** The cache points to `N:/TBuild/tdesktop` and its `out`. The solution, generated Telegram project, `CMakeFiles`, `x64`, generated sources, package and Rust/helper directories remain in place. `out/Debug` contains the linked executable and a 3,712,344,064-byte PDB. `out/Telegram/Telegram.dir/Debug` contains 1,368 objects, a PCH and MSBuild tracking files. `out/Release` and its target intermediates remain available. These checks support the next incremental Debug build at the same path.

**Logs and warnings.** Start in `H:\TBuild\tdesktop\out\B01`. The scripts are `01-protect.cmd`, `02-x64-environment.cmd`, `03-prepare-dependencies.cmd`, `04-configure.cmd` and `05-build-release.cmd`. Inspect `manual-stage-NN-diagnostics.log`, `manual-timing.log`, `manual-prepare.log` and `manual-configure.log`. Release attempt 1 is in `old/manual-release.log` with its archived stage 05 diagnostics. Attempt 2 is in `manual-release.log`. The per-project IDE logs are `out/Telegram/Telegram.dir/{Debug,Release}/Telegram.log`. No complete IDE solution transcript was located. Preparation emitted compiler conversion warnings including C4244 and C4267 and CMake deprecation warnings. The first Release log includes Rust warnings for unused code and unreachable patterns in the widget helper. CMake's failed Windows probes for POSIX headers and pthreads were followed by successful generation.

**Memory and disk.** At 14:50 Moscow time after the builds, Windows reported 18 GiB installed RAM, 12,920 MiB physical memory available and 7.56 GiB committed against a 26.52 GiB limit (18.97 GiB headroom). Windows automatically manages `C:\pagefile.sys`, then allocated 8,737 MiB. Free space was 13.50 GiB on C: and 58.13 GiB on N:. The H: volume had 5,149 GiB free, but `H:\TBuild` is a symbolic link to N:. Both the output and `B01-temp` use N:. Build-time peak commit and paging-file growth are unknown. See the [future Release checkpoint](BUILD.md#future-release-qualification).

## Source and checkout

GitHub's latest-release API returned `v7.5.3`, published December 11, 2026 at 09:15:49 UTC, with both `draft` and `prerelease` false. The release version file has zero beta and alpha flags. Fetching only the named upstream tag with `--no-tags --no-recurse-submodules` resolved it to `2ace1e894515be4cf8c9e9c69347346404effe42`. The merge base with the archived snapshot's first parent is that parent itself, `263ddc3bcf5fddfe9c383b757fcd14f98d95f4c5`. The release has 6,970 reachable commits beyond that parent. [Official release](https://github.com/telegramdesktop/tdesktop/releases/tag/v7.5.3)

The primary checkout is on the local `build/upstream-7.5.3` branch at the release. Its index, application files, build scripts and top-level gitlinks match the release. Documentation lives in the sparse `develop` worktree at `H:\TBuild\B01-docs`. The archive and its tag still resolve to `0e036887dad312a06e3f5413b17d52a5845d044e`. `main` remains at `0da5557b15ee81c608a6c00f3d6d783d2038e649`. Before cleanup, the reference executable and the old output both rehashed to `9A2CFEB9DE9F86EA3D298CE616CAAF1A588D17DDAE2C85458DE327402F1E58A0`.

The ordinary recursive submodule update advanced the source pins. Before the update, complete file backups of fcitx5-qt, hunspell and nimf were archived and verified under ignored `out/B01/*-legacy.tar`. Their old materialized links matched their old targets. Git refused to overwrite 16 `qt5/quickphrase-editor` entries and hunspell's `README`. Restoring just those entries from their old index representation with a command-local `core.symlinks=false` allowed ordinary detached checkouts of the new pins. Hunspell is clean. The remaining materializations in fcitx5-qt, hime and nimf are local. Hime kept its original revision. At acquisition the retired `dispatch` and `rlottie` directories were clean linked worktrees outside the new release manifest. The two test262 suites below have `update=none` in their respective upstream configurations. All 38 direct pins and all other initialized recursive pins match.

## December 12 preflight inputs and capacity

| Input | Requirement and observation |
|---|---|
| Compiler and SDK | VS 2026 Community, x64, `vcvars64.bat -vcvars_ver=14.44`, v143 and SDK 10.0.26100.0. The installed v18.12.2 developer prompt initialized x64 successfully. MSVC tools directory 14.44.35207, cl product version 14.44.35230.0. The SDK is installed. |
| CMake | The application declares `3.25...3.31` (minimum and policy level). The initialized environment selects VS-bundled 4.3.1-msvc1. The legacy cache recorded 4.2.3. Generation was untested at preflight. |
| Python | The release guide specifies 3.10. The active interpreter is 3.11.6. The legacy 3.10.11 venv refers to a missing `C:\Python310\python.exe`. 3.11.6 evaluated the x64 stage definitions and cache routines. End-to-end compatibility was open at preflight. |
| Qt and Rust | The release selects static Qt 6.12.1 with the Windows 7 patches and ANGLE. Qt 5.15.18 cannot supply this baseline. The new Rust stage installs 1.96.1 minimal with rust-src under `ThirdParty/rust`. The x64 umbrella library targets `x86_64-win7-windows-msvc`. User approval for that local installation is recorded. Installation was pending at preflight. |
| Libraries and tools | The build still uses `Libraries/win64` and `ThirdParty` beside `tdesktop`. MSYS2 moves from mingw64 to UCRT64 using the 2026-09-27 installer. The changed path prefix participates in both library and tool keys. |
| Selected recipe changes | OpenSSL 3.2.1 to 3.5.10, Opus 1.5.2 to 1.6.1, FFmpeg n6.1.1 to `b591b1fc0f69af869a2462963b96ef8aeeb456b6`, libjxl 0.11.2 to 0.13.0, libheif 1.21.2 to 1.23.7 and Boost.Regex 1.83 to 1.92. Preparation patches move from `4519c85c924b9da81f29d4aac045886f896ee479` to `9fe617ab53d7699e9f7d39c6f6f4104b1b48e50b`. The recipe specifies all remaining package refs and inputs, including several downloads without immutable upstream IDs. |

[Windows instructions at the pin](https://github.com/telegramdesktop/tdesktop/blob/2ace1e894515be4cf8c9e9c69347346404effe42/docs/building-win.md) · [Exact dependency recipes](https://github.com/telegramdesktop/tdesktop/blob/2ace1e894515be4cf8c9e9c69347346404effe42/Telegram/build/prepare/prepare.py)

A preflight evaluated the pinned stage/key functions for Windows x64 without running their build commands. Keys cover environment, platform-filtered commands, stage version and listed dependency-file hashes. Normal preparation skips matching keys, replaces a stale stage's directory and writes a new key after success. Explicitly naming a stage forces that stage. The initial preflight gave the following results. The cleanup check below subsequently resolved the six pending keys.

| State | Stages |
|---|---|
| Stale (23) | patches, msys64, python, NuGet, jom, gyp, lzma, mozjpeg, openssl3, rnnoise, gas-preprocessor, dav1d, openh264, libavif, libvpx, liblcms2, nv-codec-headers, regex, openal-soft, breakpad, tg_angle, tg_owt, tde2e |
| Missing (10) | rust, qt6_windows7, qt_6.12.1, tlottie, wallet-engine, tinyasr, tinylid, tmath, tmarkdown, tdesktop_rust |
| New patch inputs needed to compute key (6) | zlib, opus, libwebp, libjxl, ffmpeg, libheif |

Physical free space before acquisition was 92.5 GiB on N: and 15.9 GiB on C:. After acquisition it was about 91.9 GiB and 15.9 GiB respectively. `H:\TBuild` links to `N:\TBuild`. Existing logical file sizes were 19.77 GiB for win64 libraries, 0.49 GiB for tools and 57.55 GiB for `out`, excluding profile directories. The two legacy Qt directories alone total 9.13 GiB. Historical magnitudes suggest budgeting tens of GiB for the new dependency trees, Qt intermediates and updated application objects, plus several GiB for link/PDB temporaries. Allow space for a second copy of the final EXE (legacy size 0.19 GiB). Actual peak and final size are unmeasured. Keep heavy outputs on N: and recheck both volumes after Qt and before linking. The host exposes 12 logical CPUs and about 18 GiB usable RAM.

## December 12 preparation denial

The existing local API settings were validated and saved to the ignored `out/B01/build-credentials.cmake` before any cache regeneration. The legacy cache recorded `DESKTOP_APP_DISABLE_AUTOUPDATE=ON`. The selected upstream checkout also ignores `out/`. At this point B01 had no configuration.

From `H:\TBuild`, after x64 initialization, the attempted command was `tdesktop\Telegram\build\prepare\win.bat patches silent`. The patch stage alone had already been verified stale. The legacy patch directory was moved aside and the key directories copied for recovery. At 19:18:18 Moscow time, AppLocker event 8007 in **MSI and Script** identified the exact blocked file as `H:\TBuild\tdesktop\Telegram\build\prepare\win.bat`. Initialization and the denied invocation took about three seconds. Stage execution and application compilation time were both zero. No prepared package was reused, downloaded, updated or rebuilt for B01. Official source and submodule fetches did complete.

The old patch directory was returned to `Libraries/win64/patches` and its revision verified. The temporary copies of the old keys were placed under `H:\TBuild\legacy\6.7.5\B01-dependencies`. The prompt log is local in `out/B01/prepare-patches.log`. There was no compiler or linker failure. No application was launched or production profile inspected.

## Non-elevated authorization check on December 12

The host account's effective policy test returned `Allowed` for the upstream preparation script through both H: and N:. Its matching Script rule grants `Allow` to the built-in Administrators group (`S-1-5-32-544`). The ordinary host process reported a non-elevated token with that group marked `Group used for deny only`.

The VS 2026 x64 prompt initialized with `-vcvars_ver=14.44`. From `H:\TBuild`, a call to `tdesktop\Telegram\build\prepare\win.bat B01-authorization-check` used an unknown stage to test entry without building. Windows returned exit code 1 before upstream argument validation. At 20:47:21 Moscow time, AppLocker **MSI and Script**, event **8007**, record **3197**, identified `H:\TBUILD\TDESKTOP\TELEGRAM\BUILD\PREPARE\WIN.BAT` as the blocked file. This attempt established the restriction on the ordinary token.

The pinned commit, completed cleanup and ignored credential preload were rechecked. Physical free space was 165.71 GiB on N: and 16.66 GiB on C:. The reusable WebView2 and D3D inputs were retained. No dependency stage or application compilation ran. There had been zero application build attempts on December 12.

## Task 004 handoff

1. After authorization, start an integration branch at the accepted `develop` tip in a separate worktree. Merge the exact `v7.5.3` commit `2ace1e894515be4cf8c9e9c69347346404effe42` with both parents recorded. Retain the downstream docs, private-file ignore rules and agent policy. Take the pristine upstream application tree and gitlinks, including any legacy edits Git merged without a conflict. Before committing, compare the whole candidate tree with the pin, allowlist only downstream documentation and repository policy, and verify both ancestries after the merge. Leave the legacy branch and annotated tag as historical evidence.
2. Use the archive commit's seven-file diff against its own parent as the porting reference. Make one logical commit per ID. Start with TT-001 display identity and profile compatibility, then TT-002's panel default respecting the existing Experimental preference. Port TT-003 bounded monospace gestures and TT-004 selected-text actions with shared lexical path handling, copy protections, Shift precedence, component-bounded trust and confirmation where required. Keep recognition and menu construction free of filesystem probes. For TT-005, preserve independent media gestures and external video defaults, carry the operation across download and dispatch once on success. Use the [requirements](REQUIREMENTS.md) and [decisions](DECISIONS.md) for accepted behavior and outstanding choices. The settings page, ordinary-text recognition, mentions, private-chat indicators and deployment defaults belong to later milestones.
3. Review the five commits in the integration worktree. Fast-forward `develop` after review, then advance the primary checkout once onto a local build branch at the integration tip. Keep the upstream qualification ref at the pin. Check local submodule materializations before the transition. Reuse the same source path, dependency roots, cache and Debug objects for one grouped manual Debug x64 checkpoint. Keep Task 005 acceptance and Release distribution qualification separate.

## Legacy cleanup

The revised retention decision keeps the seven archived C++ files, the immutable refs and these records. The old executable and its build environment were retired on December 12, 2026. At cleanup B01 was pending with zero application compilation attempts. Dependency preparation and AppLocker policy were untouched during cleanup.

**Recovery checks.** All seven regular-file blobs in the archive commit were read and their Git object IDs recomputed. The archive branch and annotated tag resolve to that commit. Both private API fields in the ignored `out/B01/build-credentials.cmake` matched the old CMake cache before its removal. The preload remains present and ignored. All 1,319 file entries in the three submodule backup archives matched their original Git contents after resolving materialized links and accounting for text line endings. The `dispatch` and `rlottie` worktrees matched their historical checkouts. Both object databases still contain the recorded commits.

**Dependency reuse.** The exact preparation patch commit was already in the local `Telegram/ThirdParty/patches` object database. Reading its filtered blobs allowed an offline comparison of the six previously unresolved stage keys, including the Opus key used by FFmpeg. All six differed. In total, all 29 existing official preparation-stage keys were stale and ten stages were absent. The cached **Microsoft.Web.WebView2 1.0.1901.177** package matches the pinned NuGet requirement and passed its archive CRC check. The two **D3D compiler 10.0.22621.3233** DLLs match one another and their stored SHA-256. These inputs remain available for the official configuration to validate. NuGet, jom, gyp, existing dependency source/object caches and the installed host tools were retained. No package was prepared or built to perform these checks.

The inventory reports logical file sizes selected and removed. The measured volume delta below includes filesystem allocation effects. Profile and home directory contents were excluded from measurement.

| Directory or file | Why eligible, or why retained | Removed | Remaining |
|---|---|---:|---|
| `out/Telegram`, CMake projects/cache, x64 target directories and `.vs` indexes | Generated from the old source, compiler configuration and Qt 5 | 50.248 GiB | Project user settings and VS layouts retained |
| `out/{Debug,Release,Test}/Telegram.exe`, PDBs and `Release/Telegram.rar` | Old application outputs. The RAR contained only `Telegram.exe`. | 6.997 GiB | Profile directories, runtime logs and reusable DLLs retained |
| `out/B01/*-legacy.tar` | Verified copies of recoverable upstream submodule files | 11.90 MiB | Credential preload and original preparation diagnostic retained |
| `Libraries/win64/{Qt-5.15.18,qt_5.15.18}` | Obsolete Qt install, source payload and generated build files. The pinned release selects 6.12.1. | 8.228 GiB | 0.897 GiB, predominantly Git metadata, plus 6.33 MiB of residual worktree files |
| `Libraries/win64/{ada,libde265,protobuf}` | Discontinued standalone packages and generated outputs, including the ada single-header archive | 0.791 GiB | 0.291 GiB of Git metadata and 1,158 bytes of retained worktree data |
| Other stale `Libraries/win64` stage checkouts and `local/` | Removed identified untracked intermediates, binaries and the obsolete shared install prefix. Kept tracked stage inputs and local source differences. | 7.041 GiB | 2.525 GiB across the assessed checkouts including Git metadata |
| `ThirdParty/python` and `ThirdParty/msys64/var/cache/pacman/pkg` | Broken 3.10 virtual environment and redundant downloaded package archives/signatures | 48.52 MiB + 53.91 MiB | MSYS2 retained in place because it contains a user home |
| `Telegram/ThirdParty/{dispatch,rlottie}` | Both worktrees retired upstream. The shipped rlottie project settings matched the archived blob byte-for-byte. | 15.54 MiB | Working directories removed, Git databases retained |
| `legacy/6.7.5/Telegram.exe` | Historical reference checksum verified before removal | 198.57 MiB | Metadata and SHA-256 recorded in this document |
| `legacy/6.7.5/B01-dependencies` and retired stage key files | Temporary key backups and obsolete cache entries | 1,440 bytes | No separate legacy dependency environment |
| `out/packages/Microsoft.Web.WebView2`, `out/*/modules`, private B01 inputs and user settings | Reusable package, verified DLLs, credential preload and local state | 0 | All retained. Total `out` payload measured after cleanup was 56.23 MiB excluding `tdata` and `DebugLogs`. |

Before deletion, the candidate paths were scoped to the physical N: tree and checked for reparse points and locks. No Telegram, build or debugger process was identified in the checked process list. Each selected file passed an exclusive-open check. The initial inventory matched again before removal. A second pass identified remaining qmake-generated files, discontinued package outputs and the upstream rlottie settings file. Both passes completed without a deletion error. The three `tdata` directories under `out/Debug`, `out/Release` and `out/Test`, their runtime logs, and the MSYS2 user home were excluded. All three profile-directory boundaries were still present afterward.

**Measured result.** Removed 79,054,631,914 logical bytes (73.63 GiB). Free space on N: rose from 98,769,457,152 to 177,926,586,368 bytes, a gain of **79,157,129,216 bytes (73.72 GiB)**. Remaining capacity was **165.71 GiB on N:** and **15.86 GiB on C:**. Cleanup targeted N: only. Use these as time-of-cleanup readings. The subsequent manual stages ran under the authorized token after protecting the retained MSYS2 home.

## Recursive release pins

A leading `-` denotes an intentionally uninitialized test suite. On December 13 the full 46-entry manifest matched again. All 44 initialized entries matched their parent gitlinks, including all 38 direct pins. The primary superproject index and tracked application tree matched the pin. The three previously recorded materialized-link differences remained visible inside their submodules.

```text
 87f9d768866548b5b86e72be66c60c5abd4d9b37 Telegram/ThirdParty/GSL
 720f62bddb7226106071d4728c292cb1df519ceb Telegram/ThirdParty/QR
 b86af81982860c96295a7e95e4c60cb335615cef Telegram/ThirdParty/TooManyCooks
 b48dc46512566f5a2d41118c8c1116c4f96dc661 Telegram/ThirdParty/cld3
 1770e3559f2f6ea4a5fb4f577ad22aeb30fbd8e4 Telegram/ThirdParty/expected
 bb7dfb0c0bea189d1ebd2d4dab1a1dfbdaed347a Telegram/ThirdParty/fcitx5-qt
 9b3e6f9ab59d1fe4d9de73d3bf0fed7789f921c5 Telegram/ThirdParty/hime
 15faca15532b34db3106d50f162e5edc2503d6d6 Telegram/ThirdParty/hunspell
 19b95cd96ca7d81e392661b463dbf55b3c7a9e79 Telegram/ThirdParty/kcoreaddons
 f68108cfa85fdfeb769716ee237afc39f2f1be3b Telegram/ThirdParty/kimageformats
 c93dd003c7460b19cef70404e466b236927934c3 Telegram/ThirdParty/libcbor
 46111c61a9f49b7a9886127e679d4317478fab1c Telegram/ThirdParty/libcbor/doxygen-theme
 b974e7cf2ee7392134cc12c08b76a068cf250dd8 Telegram/ThirdParty/libfido2
 94640c63c20eacdf70e37e23198d9ab53c802ebd Telegram/ThirdParty/libprisma
 aa4647fad575d01a874aaaadcdbe8e6a40e072f5 Telegram/ThirdParty/lz4
 efe873d2da0c74450d9fc3c2c43b9199112dade6 Telegram/ThirdParty/nimf
 154a5e0f13aebc80a465336642a406d6ddfc06cf Telegram/ThirdParty/nimf/libhangul
 a0d05eaabffd719627c9e7304604d60af04acb32 Telegram/ThirdParty/nova-safe
-d53ebc8b1931d9f1541e43d59650776e4b766248 Telegram/ThirdParty/nova-safe/tests/test262
 76c76d462a1942d6fc82d7c41ead032b2719890e Telegram/ThirdParty/patches
 5ba39112d2eafbb3c851a16a537f29b445022998 Telegram/ThirdParty/range-v3
 2dae74bb693e42d850fb0adcc9045c5b71fbdeae Telegram/ThirdParty/range-v3/doc/gh-pages
 dfd598e4397bd152e6a7910b535607a62de3abf6 Telegram/ThirdParty/tgcalls
 7716f61d092ffeeae66565481c45456bd4688825 Telegram/ThirdParty/twidget
 622dab155695d26588189033b751e893fe0b8318 Telegram/ThirdParty/widget-sandbox
 fbc91d85432b967d5ad112308e6c752f7b5a9417 Telegram/ThirdParty/widget-sandbox/packages/ios/Sources/CQuickJS/quickjs
-5ef1e5723be95296f36afb0386676fed0205869c Telegram/ThirdParty/widget-sandbox/packages/ios/Sources/CQuickJS/quickjs/test262
 23a76c392170dbbd26230f85ef56c3a57e52b857 Telegram/ThirdParty/xdg-desktop-portal
 c87183a77d67f7d37e3d2d1b7eaac5e7c695e4f0 Telegram/ThirdParty/xxHash
 4011582de2ee7885c8f29560f86716829cfdfd44 Telegram/ThirdParty/zxcvbn
 0696d380eceb19c64faeb3948f958c6bad655d04 Telegram/codegen
 dad404d9ddc6e43f8977a19bc7ca0fa79d238118 Telegram/lib_base
 de724667d7bdfbf906f78fc405af1ee9f7723d49 Telegram/lib_crl
 4b1e7c89e79aaae3ffd010acbf93d40cb38b067f Telegram/lib_lottie
 6fdf60461444ba150e13ac36009c0ffce72c4c83 Telegram/lib_qr
 11b92f816e99bbe085641a61a6db917e49bdd22c Telegram/lib_rpl
 05f135f23546fc0ffa9453e39782463a3607c2b2 Telegram/lib_spellcheck
 159bddb3ccea6a9008b3fc837df7a4ddbe12cc71 Telegram/lib_storage
 29746d31247c915a9ec870241399a9d103c39f87 Telegram/lib_tl
 b23983df9dd87b6993afdcefb48daf890beb545e Telegram/lib_translate
 947266b0ffbc8624c20eac787cf7095fe4927530 Telegram/lib_ui
 02b424229c2a77e77a6dfe8a6ae9d21c8c57cbe2 Telegram/lib_webrtc
 e56d69e09908b4e41ebca99a6aeddb70bb10600e Telegram/lib_webview
 6fec0adc6d362cc536d296443e74fabcf745951d cmake
 47cf94f83b54cda59018135601e19d7fb0c77776 cmake/external/glib/cppgir
 95b9cb015fa17baa749c2b396b335906e1596a9e cmake/external/glib/cppgir/expected-lite
```

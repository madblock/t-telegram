# Legacy audit · Task 001

12 December 2026 · Canonical workspace `H:\TBuild\tdesktop`. The working executable is the studio's behavioral reference. This audit used Git objects, current files and static executable metadata. No build, configuration, executable launch, profile access or application edit was performed.

## Executive summary

Seven unstaged source edits implement the five entries in [CUSTOMIZATIONS.md](CUSTOMIZATIONS.md). The studio started from upstream development HEAD four commits after the 6.7.5 release. Reconstructing the legacy tree from the release tag alone would lose upstream changes, including a different UI library revision. The project root and historical Explorer action could not be recovered as special-case logic. The official automatic updater is disabled by the generated build configuration. The main public-release questions concern shell dispatch of paths from messages and profile selection after changing the application name.

## Source provenance and initial state

| Evidence | Finding |
|---|---|
| Official release | `v6.7.5`, commit `ca3eb7dca4fbbe0ec12df8145c13157f245535e1`. The local tag resolves directly to the commit. A read-only `git ls-remote` against the official GitHub URL independently returned the same SHA. |
| Original source baseline | `263ddc3bcf5fddfe9c383b757fcd14f98d95f4c5`, “Fix possible crash in widget destruction.” Clone reflog records this SHA as the initial checkout. `git describe` gives `v6.7.5-4-g263ddc3bcf`. |
| Branch and tags | Local `dev` tracks `origin/dev` at the same commit, also `origin/HEAD`. No tag points at HEAD. 838 local tags. No other local branches, zero commits on local branches outside the remote-tracking refs. |
| Remote | Only `origin`, fetch and push URL `https://github.com/telegramdesktop/tdesktop.git`. All branch heads covered by the fetch refspec. Remote-tracking refs describe the clone's snapshot. |
| History | Non-shallow, 22,799 commits reachable from HEAD down to root `6d9ac2c4758fef40b865c4df1ee3211dab985392`. No partial-clone/promisor setting found or missing reachable objects reported. This describes retained history, including the snapshot's other refs, without claiming it contains later upstream updates. |
| Index and working tree | No staged change, added/deleted application file, or top-level untracked file initially. Seven unstaged application files and four dirty submodules. Ignored build tree `out/` per root `.gitignore:1`. Neither requested report existed. |
| Git location | Git resolves top level and Git directory to `N:/TBuild/tdesktop` and `N:/TBuild/tdesktop/.git`. All workspace inspection used the H: alias. |

The four upstream commits in oldest-first order are `1c94acdeca` (media context menu placement), `7cd4bd3cd4` (text appearance animation), `4009a47377` (streamed-text wrapping) and `263ddc3bcf` (widget destruction). Relative to the tag they modify the following ten files under `Telegram/SourceFiles/` and one gitlink. None overlaps the seven local edits.

- `boxes/send_files_box.cpp`
- `data/data_session.cpp` and `data/data_session.h`
- `history/history_item.cpp` and `history/history_item.h`
- `history/history_streamed_drafts.cpp`
- `history/view/history_view_element.cpp` and `history/view/history_view_element.h`
- `history/view/history_view_message.cpp` and `history/view/history_view_message.h`
- `Telegram/lib_ui` advances from `bcb18cb15d913ec0735ae3b3bbb15941d5772f5b` to `798f246338fffa6884cbd2bc02949a40ea1afac5`.

## Discovery reconciliation

All seven files below are tracked, unstaged and semantically different under a CR-at-EOL-insensitive diff. Their index uses LF, worktree CRLF, with text auto-detection and `core.autocrlf=true`. No standalone line-ending-only change, edited build script, branding resource or generated source was found.

| Relative to Telegram/SourceFiles | Marker evidence | Result |
|---|---|---|
| boxes/about_box.cpp | None | TT-001 About title |
| chat_helpers/tabbed_panel.cpp | 32 | TT-002 option default |
| core/click_handler_types.cpp | 531 | TT-003 Code/Pre path handler |
| core/version.h | None | TT-001 name constant |
| history/history_inner_widget.cpp | 3161 | TT-004 selected path actions |
| info/profile/info_profile_actions.cpp | None | Identical to tag and clone HEAD after Git text conversion |
| window/window_main_menu.cpp | None | TT-001 footer |
| window/window_session_controller.cpp | 3207–3317, seven marker lines | TT-005 media routing and modifier include |

A case-insensitive search allowing separators in T-VFX found the four marked application files. A separate pass over superproject tracked files using UTC LastWriteTime strictly after 2026-04-09 05:40:00Z yielded exactly these eight candidates. The profile action file was timestamped April 12 at 11:37:20Z. This method excludes build output, external dependencies and gitlink interiors, which were inspected separately through Git. It avoids traversing both H: and N:. Neither the timestamp nor the compiler resource version establishes authorship. The checkbox, “Open in Explorer”, project-root and historical Ctrl-condition leads are reconciled in the inventory.

## Submodules

All 35 recursive checkouts match their recorded commits at clone HEAD. No index change or different checked-out commit. Four dependency working trees report Unix symlinks materialized as ordinary files or directories. Comparing each materialized file to its local link target, allowing CRLF, found matching contents throughout. The materialization mechanism and timing are inferred. There is no evidence for a studio patch to these libraries.

| Under Telegram/ThirdParty | Git status inside dependency | Content comparison |
|---|---|---|
| fcitx5-qt | 50 type changes, directory link `qt6/dbusaddons/interfaces` reported deleted, 3 untracked children | 53 files match targets |
| hime | 10 type changes, directory link `icons/30x30` reported deleted, 50 untracked children | 60 files match targets |
| hunspell | `README` type change | Matches target |
| nimf | `NEWS` type change | Matches target |

Preserve these pre-existing states locally. They do not belong in a downstream source patch. The checkout reports `core.symlinks=true` today. Exact recursive pins appear at the end of this report.

## Windows layout, toolchain and executable

| Item | Observed evidence |
|---|---|
| Physical storage | `H:\TBuild` is a directory symbolic link to `N:\TBuild`. The current `out` has ordinary Directory attributes and no link target. `C:\TBuild\tdesktop\out` was absent. The historical mklink command does not describe the current output location. |
| Dependencies | `H:\TBuild\Libraries\win64` contains the prepared libraries, including Qt, FFmpeg and OpenSSL. `H:\TBuild\ThirdParty` exists. The guide's reversed `win64\Libraries` layout is absent. Cached Qt5_DIR points into `Libraries/win64/Qt-5.15.18/lib/cmake/Qt5`. |
| CMake | Cache 4.2.3, metadata directory `4.2.3-msvc3`. Source root cached as H:. Visual Studio 18 2026 generator, Community instance, x64, v143. Multi-config Debug, Release, MinSizeRel and RelWithDebInfo. |
| Compiler and SDK | Cached host/target x64 compiler in MSVC 14.44.35207, compiler version 19.44.35225.0 at configuration. Installed cl.exe at that path now reports 19.44.35230.0. Generated Windows SDK target 10.0.26100.0. VS 18 Community vcvars64.bat exists. The exact historical shell invocation remains user-reported. |
| Flags | Release C++ flags `/O2 /Ob2 /DNDEBUG`, common `/DWIN32 /D_WINDOWS /EHsc`, multithreaded static CRT with debug variant for Debug. Packaged dependencies off, special target empty, API test option off. |
| Output | `out/Telegram.slnx`, generated VC projects, CMakeFiles, modules, packages, x64, Debug, Release and Test directories. Release contains Telegram.exe and Telegram.pdb. |
| Space at inspection | Approximately 92.7 GiB free on N: (where source, output and libraries reside), 17.7 GiB on C:, 5.03 TiB on H: itself. H: free space does not measure capacity behind its TBuild link. |
| Executable | `out/Release/Telegram.exe`, PE machine 0x8664 (AMD64), 208,220,160 bytes, filesystem last-write 2026-04-12 20:27:04 UTC. Authenticode status NotSigned. |
| Windows version resource | File/product version 6.7.5.0, product name and description “Telegram Desktop”, company “Telegram FZ-LLC”, empty OriginalFilename. |
| SHA-256 | `9A2CFEB9DE9F86EA3D298CE616CAAF1A588D17DDAE2C85458DE327402F1E58A0` |

Binary literals include the downstream name, selected-text menu label and locating toast. This corroborates the build family. It does not identify every compiler input or prove byte-for-byte reproducibility. The clone, dependency preparation and credentialed configure commands are historical notes. Cached absolute paths, compiler servicing changes, Qt version, gitlinks, dependency recipes and generator/SDK choices may constrain incremental reuse across an upgrade. Retain the reference build and evaluate reuse in a separate approved milestone. Budget one or two incremental builds per day during implementation.

## Identity, updates and sensitive information

The user reports direct binary replacement, retained sessions, side-by-side operation and disabled automatic updates. TT-001 documents the exact paths by which branding affects working directory and downloads. No custom installer, protocol registration, separate application ID or profile migration was recovered. Coexistence and session continuity depend on launch layout and were not exercised.

`cmake/variables.cmake:14–34` defaults DESKTOP_APP_DISABLE_AUTOUPDATE on for an empty special target. The cache explicitly records ON. `Telegram/cmake/telegram_options.cmake:39` defines TDESKTOP_DISABLE_AUTOUPDATE, also present in the generated Telegram project. `core/update_checker.cpp:62` sets the disabled state and conditionally compiles updater code. `Telegram/CMakeLists.txt:2209` gates updater build integration. This is upstream configuration, with no studio updater source diff. Preserve the effective build setting for future distributions independently of UI preferences.

Both API cache entries are populated and API test mode is off. `Telegram/cmake/telegram_options.cmake:8–19` declares and validates the options, and `Telegram/CMakeLists.txt:2120–2121` supplies compile definitions. This supports the reported configuration via command-line CMake definitions. The issuing account and registration procedure cannot be established from the cache. Treat the cache, generated projects, build logs, debug symbols and compiled application as potentially containing credentials or identifying build paths. A public binary necessarily needs a separate credential/distribution decision. No credential values belong in this report.

The entire seven-file source diff was inspected. No embedded studio API credentials, proxy credentials, tokens or authentication state were identified. The approved studio path is public by permission. Keep the ignored build tree, private deployment JSON, session data and machine-specific caches out of future commits. This working-tree review does not certify every historical object for publication. Audit the selected public refs and release payload before publishing.

## Existing repository guidance and public README

`AGENTS.md` is tracked upstream, introduced by `9468dad455` and last changed at this baseline by `8fecab58a9`. It documents code style, settings serialization, Debug-only development builds and stopping on locked outputs. Its example paths, VS 2022 and dependency layout differ from this machine. Keep the guide intact. The original root README is tracked. Neither the release nor HEAD supplies `.github/README.md`. GitHub displays that location ahead of root and docs, so it is available for a future downstream README. [GitHub README precedence](https://docs.github.com/en/repositories/managing-your-repositorys-settings-and-features/customizing-your-repository/about-readmes)

## Approved project direction

- Establish public `t-telegram` with full upstream history, separate upstream remote, `develop` for development and `main` for accepted production. Future authorization may allow independent develop commits and pushes. User acceptance gates releases. Preserve the original legacy state first and audit public history. Keep project documentation under `docs/t-telegram/` and retain the upstream README.
- Track an independent downstream version alongside exact upstream version and SHA. Preserve the Windows x64 Telegram.exe filename, existing profile compatibility where practical, and disabled official automatic updates. No installer or custom updater. Adjust public naming/branding to applicable upstream licensing and Telegram API terms. A custom logo is a later option. Publish accepted executables through GitHub Releases after expanded functionality is accepted.
- Add native **Settings → Advanced → T-VFX customizations** adjacent to Experimental settings. Enable independent user-facing features by default, persist installation-wide across accounts, restore upstream behavior on disable and apply immediately where practical. The studio root must be configurable. Identity, credentials and updater policy are distribution decisions. Settings architecture remains open.
- Optional executable-adjacent `t-telegram.defaults.json` supplies deployment defaults including proxy settings. Apply once per new configuration revision, permit later manual changes and manual reapplication, preserve omitted settings and sessions, reject invalid configurations atomically, and operate normally if absent. Never log proxy credentials. Publish fictional examples only. Schema and application mechanism remain open.
- Future username highlighting targets complete case-insensitive parsed literal mentions of the current account in groups, supergroups and forum topics. Preserve clicks, content, selection, editing and copying. Exclude ID mentions, code and ordinary word matches. Use theme-aware colors, preferably dark red on light red in the light theme, with a switch.
- Future unread private chat indicator adds @ alongside the normal count for unread human private chats, including muted chats, archives and all folders. Exclude bots, Saved Messages, zero unread and manual-unread-only chats. Preserve group/channel mention behavior. Presentation only, with a switch and no changes to counters, actual mentions, navigation, notifications, read state or synchronization.

## Decision queue and next milestone

1. **Before preservation.** Approve the seven files on the exact clone SHA as the recovered source snapshot. Is there another legacy source copy for the missing studio-root mapping or Explorer action? Additional evidence can be recorded separately without delaying preservation of this tree.
2. **Before filesystem feature porting.** Supply example input/output paths for the configurable root. Which targets and network probes should be allowed from untrusted messages, and when should the application ask before opening them?
3. **Before gesture acceptance.** Should Shift reveal after asynchronous saves? Should video/GIFV inversion be independently configurable? Confirm the different Ctrl+Shift precedence for text and media.
4. **Before distribution.** Which portable, installed and fallback profile layouts must survive replacement? Set the downstream version, public identity and release credential policy. Signing and release verification can be decided at that milestone.
5. **Deferred to settings and new feature design.** Reconcile TT-002 with Experimental settings, choose persistent storage and define the JSON revision/schema. Agree appearance and manual acceptance examples for the two new presentation features.

Recommended next task, subject to approval: preserve the verified legacy source on its actual upstream parent, record provenance and binary checksum, and audit the prospective public history. Keep upgrades, settings implementation, compilation and release publication in separate milestones.

## Preservation checks

The comparison protocol records HEAD and all refs, local config, index entries, pre-existing dirty and untracked paths and their file hashes, recursive submodule HEADs, index entries and working-tree differences, and the executable digest. The final check excludes exactly the two report paths from the working-tree comparison. No fetch, ref update, branch operation, staging, commit, push or build was part of this investigation. The release tag query reads remote references only. Source and executable were read without launching Telegram or accessing active profile data.

## Recursive submodule revisions

Paths are relative to the repository root.

```text
Telegram/ThirdParty/GSL  87f9d768866548b5b86e72be66c60c5abd4d9b37
Telegram/ThirdParty/QR  720f62bddb7226106071d4728c292cb1df519ceb
Telegram/ThirdParty/cld3  b48dc46512566f5a2d41118c8c1116c4f96dc661
Telegram/ThirdParty/dispatch  886ca22f659c53dae66a40ee8266c7aae9bb97cd
Telegram/ThirdParty/expected  292eff8bd8ee230a7df1d6a1c00c4ea0eb2f0362
Telegram/ThirdParty/fcitx5-qt  c743b12e6780edf1dcfe9071531c80f050cacb95
Telegram/ThirdParty/hime  9b3e6f9ab59d1fe4d9de73d3bf0fed7789f921c5
Telegram/ThirdParty/hunspell  22c3381e2066bed616250d373fc5c935598b564a
Telegram/ThirdParty/kcoreaddons  fd84da51b554eac25e35b1e3f373edaab3029b15
Telegram/ThirdParty/kimageformats  df82311a1081e576c4ac020204578bb8a81b21ec
Telegram/ThirdParty/libprisma  23b0d70f9709da9b38561d5706891a134d18df76
Telegram/ThirdParty/lz4  5ff839680134437dbf4678f3d0c7b371d84f4964
Telegram/ThirdParty/nimf  498ec7ffab3ac140c2469638a14451788f03e798
Telegram/ThirdParty/range-v3  a81477931a8aa2ad025c6bda0609f38e09e4d7ec
Telegram/ThirdParty/range-v3/doc/gh-pages  2dae74bb693e42d850fb0adcc9045c5b71fbdeae
Telegram/ThirdParty/rlottie  8c69fc20cf2e150db304311f1233a4b55a8892d7
Telegram/ThirdParty/tgcalls  24876ebca7da10f92dc972225734337f9e793054
Telegram/ThirdParty/xdg-desktop-portal  23a76c392170dbbd26230f85ef56c3a57e52b857
Telegram/ThirdParty/xxHash  bbb27a5efb85b92a0486cf361a8635715a53f6ba
Telegram/codegen  bed44322dcf4a8e3047873a9d0085f5a968f3dfa
Telegram/lib_base  4d1a6b8a88ac0b0344afd79731a9ae69be6b0dbe
Telegram/lib_crl  f770e4e8be24553b22278a8ac07f5eb3c7aa6547
Telegram/lib_lottie  49d67cf66d3573cd71a3228af47a4ac59b64fc90
Telegram/lib_qr  6fdf60461444ba150e13ac36009c0ffce72c4c83
Telegram/lib_rpl  c57cccffb01d85570decd7fccb88419c9a682e63
Telegram/lib_spellcheck  6fa694087b25e0a2cf997dfca9e54d327e031743
Telegram/lib_storage  ccdc72548a5065b5991b4e06e610d76bc4f6023e
Telegram/lib_tl  665160f91565bab00ecab65df3a17438e91e44ec
Telegram/lib_translate  09c10726220e6862ca91d39b5dec5119aa0177bc
Telegram/lib_ui  798f246338fffa6884cbd2bc02949a40ea1afac5
Telegram/lib_webrtc  b0c28ed41034860c671ad4f7533dd476cc356072
Telegram/lib_webview  ab20dc8b33fde5a1d936ad96a65f735e76f051ae
cmake  4088db229d9132e1ff2e6758ad7ae28e5116fea6
cmake/external/glib/cppgir  47cf94f83b54cda59018135601e19d7fb0c77776
cmake/external/glib/cppgir/expected-lite  95b9cb015fa17baa749c2b396b335906e1596a9e
```

## Task 002 preservation record

| Evidence | Result |
|---|---|
| Source | The exact parent is upstream `dev` at `263ddc3bcf5fddfe9c383b757fcd14f98d95f4c5`. Commit `0e036887dad312a06e3f5413b17d52a5845d044e` contains only the seven approved source paths, all regular files. `archive/legacy-6.7.5` and annotated tag `tt-legacy-6.7.5` identify this commit. |
| Content checks | The staged and committed blob IDs match the pre-staging source under the existing Git text conversion rules. Raw working-file hashes separately cover CRLF, whitespace and all original T-VFX comments. |
| Executable | Original `H:\TBuild\tdesktop\out\Release\Telegram.exe` and preserved copy `H:\TBuild\legacy\6.7.5\Telegram.exe` have SHA-256 `9A2CFEB9DE9F86EA3D298CE616CAAF1A588D17DDAE2C85458DE327402F1E58A0`. Size 208,220,160 bytes, version 6.7.5.0. This is a behavioral reference. No rebuild or binary release accompanied preservation. |
| Dependencies | All 35 recursive HEADs match the table above. The four materialized-link working trees remain local. The downstream commits contain no gitlinks. |
| Repository | The independent public repository is [madblock/t-telegram](https://github.com/madblock/t-telegram), default branch `main`. Official `upstream` retains its fetch configuration and local `dev` tracks `upstream/dev`. Downstream `origin` receives only `main`, `develop`, the archive branch and the annotated tag. |
| Initial setup | `main` and `develop` share the initial documentation and maintenance baseline. The original root README and license files belong to upstream. Downstream landing page and instructions live separately. GitHub Actions was disabled before the initial push to prevent inherited build workflows from running. |

The publication review is scoped to the seven-file delta, setup documents, maintenance changes and intended refs above the verified upstream parent. Private deployment JSON, session data, local credentials, build cache, symbols and binaries are outside the downstream commits. Public binary distribution requires a separate credential and licensing review.

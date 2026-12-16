# T-Telegram legacy customization inventory

Task 001 · Windows x64 · 12 December 2026. This is a source inventory. Acceptance checks below are proposed, and no interactive tests were run. Paths and line numbers refer to the preserved working tree under `Telegram/SourceFiles/` unless indicated otherwise.

## TT-007 · Unread private messages

Windows dialog rows paint a native @ beside positive unread counts for other human users, including muted and archived chats. The icon follows the counter's muted styling. Narrow rows put it above the number when space is tight or another badge needs the second slot. Telegram's unread and mention state stays unchanged.

## TT-006 · Username mentions

Windows chat bubbles add display-only semibold and color formatting to complete literal mentions of the account's primary username in groups, supergroups and forum topics. The Windows text shaper includes the owner badge padding in the first and last glyph advances. The renderer rounds the tint at half the badge height. The selected color tints the bubble by 14%. The foreground blends toward chat text and adjusts toward black or white if contrast falls below 4.5:1. Spoiler spans use foreground only so the background cannot give away a concealed mention. Native text selection uses the chat's selection colors.

The native Chat Settings palette and custom editor save a separate application-wide RGB value. Disabling highlighting retains it. Restore defaults returns it to red. Color changes repaint existing highlighted views.

The switch under **T-VFX customizations → Chat highlights** defaults on and participates in **Restore defaults**. Flat chat captions use the message renderer. Rich pages and the separate media viewer have their own renderers.

## Task 007C Windows context menus

Media bodies show the shortcuts in the click matrix below. Image, video and GIF/GIFV menus put the preferred viewer first. Other files retain their ordinary action and offer explicit external opening and location. Shared stories use story download rights. Captions, transfer controls and already-open viewers omit media shortcuts. A clickable path takes priority over its attachment at the pointer.

Path menus offer Open, Copy, Locate and **Copy with "/"**. A clickable path lists the ordinary action first. A selection without a matching click handler has no hints. Copy follows the Windows separator setting and **Copy with "/"** always uses forward slashes.

## Task 007D Path wrapping

The Windows build applies a scoped word-break hook to a generated copy of the pinned lib_ui word parser. During message layout, recognized automatic and inline monospace paths allow breaks on either side of a separator, keeping the UNC pair together. Telegram fits complete components and splits oversized ones at grapheme boundaries. Each path keeps its original text range and handler.

## Task 007B Windows message paths

Ordinary message text and captions rendered in the message body recognize studio paths under the configured UNC root. Whitespace ends a path even in quotes. The local text renderer preserves existing links, spoilers and code. Inline monospace and exact selections still accept spaces. Separate grouped-document captions, rich pages and fenced code blocks keep their upstream rendering.

Automatic recognition and Windows separator display both default on. The gesture matrix below applies to recognized automatic and inline monospace paths. Path-specific copying follows separator display. **Copy with "/"** uses forward slashes for all three path sources. Open and Show in Folder use the existing Windows dispatcher. When a selection and a hovered path qualify, the selection supplies the single set of actions.

Existing message views update on their next text layout or recreation. Clicks and menus consult the current preferences and trusted root. Telegram's message and selection clipboard formats use the original text.

## Task 007A Windows interactions

Task 006 was accepted after the user's Debug build and runtime tests. The following matrices describe the new Windows source, pending grouped Debug acceptance.

| Target and ordinary-click preference | Click | Ctrl+click | Shift or Ctrl+Shift |
|---|---|---|---|
| Recognized monospace path, ordinary-open off (default) | Copy | Open | Locate |
| Recognized monospace path, ordinary-open on | Open | Copy | Locate |
| Image, video or GIF/GIFV, external off | Telegram viewer | External | Locate |
| Image, video or GIF/GIFV, external on | External | Telegram viewer | Locate |
| Round video, animated message sticker, photo/video story or other file | Upstream action | External | Locate |

Monospace shortcuts and selected path menus default on. The trusted root defaults to `//Server2/Files/Projects/`. Selected menu actions and Debug selection diagnostics remain independent. Images default to internal, videos and GIF/GIFV to external. A round message and a video sticker retain their own ordinary interactions even when encoded as video.

TT-005 uses the actual asset and the existing file save/download handlers. A later explicit click can replace the pending intent for that media in the same window. Completion consumes it once. External launch retains file warnings. Protected content, TTL media and stories without download rights cannot be exported. Live stories have no downloadable story file. Message sticker modifiers use the original TGS or WebM asset and depend on a Windows association. Interactive emoji, reveal-spoiler controls, sticker pickers, playback seeks and story navigation retain their native controls.

## Task 004 port to Telegram Desktop 7.5.3

**B02 accepted.** The user compiled and tested the corrected Windows Debug x64 application and accepted TT-001 through TT-005. The table describes the 7.5.3 port. The historical inventory below describes 6.7.5.

| Change | Commit | Implementation and difference from the archive |
|---|---|---|
| Integration | `040e8b29981d6b373c87f58d29e8f9c48c3e489e` | Parents are accepted `develop` at `9f7183b93a8f2316b1fd2a7071f4389ca2d875d6` and qualified upstream `2ace1e894515be4cf8c9e9c69347346404effe42`. A full-tree comparison found only the downstream landing page, docs, agent guidance and ignore rules. Application files, upstream build scripts, gitlinks, README, LICENSE and LEGAL match the pin at this commit. |
| TT-001 | `5fe29f6cb82c4f47eca631ab86c76e1d96369b8d` | `core/downstream_branding.h` supplies display identity and the independent `0.1-dev` label. `AboutBox` shows the build as unofficial alongside the upstream version. The main-menu name links to the downstream project. Tray, notification, system media controls and URL-handler display strings use the display name. `AppName` still selects the upstream fallback profile and default download folder. PE, protocol and app identifiers, filename and logo retain their upstream values. |
| TT-002 | `be707f8c64ef322f69f5beed992518bb6b096151` | `ChatHelpers::TabbedPanelShowOnClick` in `chat_helpers/tabbed_panel.cpp` defaults to true. The existing Experimental key and panel event filter still control click/hover. Upstream serializes deviations from its default. An explicit stored false is honored. An absent value, including an old choice indistinguishable from the old default, receives the new default. |
| TT-003 | `f9471eaa866e6b7c2fed7fb1ffb40741231e74f2` | `MonospaceClickHandler::onClick` keeps upstream left/middle-button copying. On Windows, Shift requests reveal, including with Ctrl. Ctrl alone requests open. Only a modifier gesture invokes `Platform::File::StudioPath`. Unrecognized text falls through to the original clipboard/toast behavior. |
| TT-004 | `b8188c340a`, `83af8c3759` | The initial port covered both branches of the main history menu. The correction also covers the list menu used by replies and pinned messages. Both pass the visible selected text to the TT-003 parser inside the upstream copy and text-selection gates. |
| Shared confirmation | `8d85d4cf6e9d0c769be4282b3fa097b78ba1f0c4` | `Platform::File::DispatchStudioPath` closes the confirmation before handing the action to Windows. Cancel leaves the target untouched. The prompt lives in `Telegram/Resources/langs/lang.strings`. |
| TT-005 | `96000904958d1d79b6d3f6f0c9917456ddcd335c` | `Window::SessionController::chooseMediaAction` implements the gesture matrix below. `beginMediaAction` and `finishMediaAction` keep one intent per media key per window. Repeated gestures update that intent, and separate media can complete independently. `saveDocumentForAction` uses `DocumentSaveClickHandler::Save` and the document’s terminal progress notification. `PhotoData::loadForExternalViewer` ties completion to the photo loader. A successful photo save or document path dispatch consumes its intent. Cancellation, failure, a closed controller or a locked application suppresses dispatch. Stories, themes, protected media and the ordinary document resolver retain their routing. |

**Windows path policy for B02.** The parser in `platform/win/file_utilities_win.cpp` accepts absolute drive and UNC paths with mixed separators and preserves interior spaces and dots. It rejects malformed components, traversal (including `.` and `..`), alternate streams, reserved device names, namespace prefixes and control/format characters. Rejected monospace text keeps copy behavior. Recognition and menu construction perform no file or network probes. The normalized trusted prefix `//Server2/Files/Projects/` includes the trailing component separator and matches case-insensitively.

The approved direct-open suffixes are `exr, dpx, png, jpg, jpeg, tif, tiff, mov, mp4, avi, mxf, mkv, wav, mp3, aif, aiff, abc, obj, fbx, usd, usda, usdc, bgeo, bgeo.sc, pdf, docx, xlsx, pptx, txt, csv, rtf`. Matching is case-insensitive. Within the trusted root, Explorer reveal works directly for any accepted path regardless of extension. Open requires confirmation for unlisted or extensionless files. A trailing separator or an entire UNC share indicates a directory and opens in Explorer, subject to the upstream executable-name check. Outside the trusted root, both actions require confirmation. Windows handles missing targets after dispatch.

**Historical Task 004–006 Windows media routing**

| Eligible media | Ordinary | Ctrl | Shift or Ctrl+Shift |
|---|---|---|---|
| Photo or viewable non-video document, upstream external viewer off | Internal | External | Reveal |
| Video or GIFV, upstream external viewer off | External | Internal | Reveal |
| Any eligible media, upstream external viewer on | External | External | Reveal |

**Verification.** The initial 21 passing checks covered four customizations. The user subsequently verified the corrected TT-004 menu and Windows Debug selection diagnostic. [Acceptance record](TESTING.md#b02-restored-customizations)

## Baseline and scope

The official release tag `v6.7.5` points to `ca3eb7dca4fbbe0ec12df8145c13157f245535e1`. The original clone was on upstream `dev` at `263ddc3bcf5fddfe9c383b757fcd14f98d95f4c5`, four commits later. Comparing the release to HEAD attributes those commits to upstream. Comparing HEAD to the working tree isolates the seven studio-edited files. All seven have the same baseline content at the tag and HEAD. The table counts five logical customizations, including one identity change. TT-005 covers a shared media-opening gesture, with a video-specific exception worth deciding separately. The updater is a build setting documented in [the audit](LEGACY_AUDIT.md).

| ID | Recovered change | Current source | Future configuration |
|---|---|---|---|
| TT-001 | Display the downstream application name | `boxes/about_box.cpp:66`, `core/version.h:23`, `window/window_main_menu.cpp:387` | Distribution identity |
| TT-002 | Open the emoji, sticker and GIF panel by click by default | `chat_helpers/tabbed_panel.cpp:28–34` | Existing Experimental switch |
| TT-003 | Open or reveal a path in monospace message text | `core/click_handler_types.cpp:524–557` | Independent switch |
| TT-004 | Add open and reveal actions for selected text containing a path | `history/history_inner_widget.cpp:3150–3171` | Independent switch |
| TT-005 | Override the media viewer with Ctrl or reveal media with Shift | `window/window_session_controller.cpp:3204–3244,3283–3321` | Switch for media gestures. Decide separately on video default |

All five changes are confirmed by the upstream diff. Their inferred purposes are to identify the build, avoid hover activation, and shorten studio file navigation respectively. Actual shell results depend on the machine, permissions and installed associations.

## TT-001 · Application name

`AboutBox` changes the box title, `MainMenu::MainMenu` changes the linked footer label, and `AppName` changes the shared display name from “Telegram Desktop” to “T-Telegram Desktop”. All three edits lack markers. The footer still points to the official website. About still calls `currentVersionText()`. The numeric and printable versions, `AppFile`, Windows `AppId`, legacy migration name and executable resources have no studio edit. The current build has no independent downstream version.

The shared constant also feeds the Windows tray tooltip, notifications, media controls, default downloads folder for ordinary accounts (`core/file_utilities.cpp:168`) and the Windows roaming application-data fallback (`platform/win/specific_win.cpp:236–245`). Windows startup first checks portable/custom working-directory conditions and can use the executable directory when writable (`logs.cpp:353–375`). Replacing the binary in place can therefore preserve the active profile, as reported by the studio. A different working directory can select different data. No edited profile serializer or session migration was found.

**Port and verify.** Decide on a stable data-directory policy before further renaming. With disposable profiles, check a writable portable installation, the application-data fallback, downloads, tray, About, footer link and version resource. Accept the display identity separately from profile selection. No user switch.

## TT-002 · Click-only panel by default

The `// T-VFX` line precedes the single added initializer `.defaultValue = true` on `TabbedPanelShowOnClick`. Upstream's toggle defaults to false. With the new default, `TabbedPanel::eventFilter` at line 488 skips hover enter/leave handling. `ShowPanelOnClick()` at line 40 also feeds `history/history_widget.cpp:2958,3051` and `inline_bots/bot_attach_web_view.cpp:2831`. Clicking still opens the panel. This changes the default of an existing option, with no added checkbox, storage format or forced value on startup.

**Port and verify.** The option key is `tabbed-panel-show-on-click`, exposed by `settings/settings_experimental.cpp:207`. Reconcile that control with the requested settings page so two controls cannot disagree. Check hover and click in chat and in the attachment web view with a fresh test profile, explicitly switch the option off, then restart and verify the saved choice.

## TT-003 · Monospace path gestures

`core/ui_integration.cpp:382–385` creates `MonospaceClickHandler` for parsed Code and Pre entities. Its `onClick` accepts left and middle buttons. At line 531, “T-VFX Open file or folder if Ctrl is pressed, Shift for Explore” introduces a synchronous `QFileInfo(_text).exists()` check, even on an ordinary click. The first matching modifier returns early. The fallback shows the copied-text toast when a window is available and copies trimmed text. Path testing uses the original untrimmed text.

| Left or middle click | Upstream | Existing file or directory | Missing target |
|---|---|---|---|
| Ordinary | Copy | Copy | Copy |
| Ctrl | Copy | “Opening …” and shell open | Copy |
| Shift | Copy | “Locating …” and Explorer reveal | Copy |
| Ctrl+Shift | Copy | Shell open, Ctrl wins | Copy |

Toast display requires a session window. Dispatch does not. No plain-text linkification, project lookup, substring extraction, quote stripping or drive mapping was added. Windows paths with drive letters and UNC names can work when Qt resolves the complete text. Relative paths can also match against the process working directory. Opening a directory invokes its shell association. Revealing it requests selection of the directory itself.

**Port and verify.** Use a harmless file with spaces, a directory, a missing path and an authorized test share. Exercise both buttons and each modifier in inline and multiline code, then repeat with surrounding text or whitespace. Check clipboard preservation on open/reveal and ordinary copying when disabled. See the shared path concerns below.

## TT-004 · Context menu for selected paths

In `HistoryInner::showContextMenu`, “T-VFX Open file or folder, Explore” at line 3161 adds two actions after the existing copy action. The pointer must be on the selection, selected text must be nonempty and copying must be permitted. The entire `getSelectedText().expanded` value must resolve via `QFileInfo::exists()`. Each action captures the file info and uses its absolute path. “Open a File” can also open a directory. “Show in Folder” requests Explorer selection. Neither action tests keyboard modifiers. Upstream offers the existing selection actions without these two additions. A nonexistent target leaves the ordinary menu.

**Port and verify.** Keep the copy-restriction gate and the distinction between expanded selection and rendered text. The English labels and TT-003 toast text are literals. Test exact and partial selections in ordinary messages, paths with spaces, directories, missing paths, copy-restricted content, and opening a menu outside the selection. Check both actions with a benign target. Disabling the feature should remove both entries.

### Shared filesystem behavior and boundaries

TT-003 and TT-004 have no studio-root constant, prefix restriction or translation stage. `//Server2/Files/Projects/` can participate as an ordinary accessible UNC path. No application-source match for the host, historical `runSelectedPath` or “Open in Explorer” was found. The URL confirmation dialog near `core/click_handler_types.cpp:310` contains upstream copy actions. Exact case-sensitive ASCII/UTF-16LE checks of the executable likewise found neither the host spelling supplied nor that menu label. A configurable root is approved future scope. Its intended transformation still needs examples of input and expected output.

`core/file_utilities.cpp:150–162` dispatches both operations. Windows `platform/win/file_utilities_win.cpp:296` passes the native path as the ShellExecute open target. `Telegram/lib_base/base/platform/win/base_file_utilities_win.cpp:57` uses shell item selection, with an Explorer `/select,` argument fallback. No custom command interpreter appears in the edits. Opening an existing target can still activate an executable, shortcut or registered application. These calls omit the attachment resolver's extension, executable and IP-revealing-path checks in `data/data_document_resolver.cpp:75`. A menu opening or simple code click can probe a network share before the user chooses to open anything, with latency, network contact and possible authentication consequences. A successful existence test does not guarantee later access or the same target at activation. Review trust boundaries and confirmation policy before public distribution.

## TT-005 · Media opening, reveal and video default

`Window::SessionController::openPhotoExternal` is used by message and peer-photo overloads at lines 3257 and 3277. `openDocument` changes only the `showInMediaView` branch, after story routing, excluding themes from external routing. Other documents continue to `Data::ResolveDocument`. The modifier header at line 128 supports both changes. Markers at 3207, 3216, 3233, 3293, 3300, 3313 and 3317 describe the Ctrl/Shift branches. The live test uses positive Ctrl for ordinary media. It inverts Ctrl only for `isVideoFile() || isGifv()`.

For an immediately usable file with the upstream Experimental `external-media-viewer` **off**, the following are the results. “Internal” means the normal Telegram media view.

| Click | Upstream eligible photo/document | T-Telegram photo | T-Telegram eligible non-video document | T-Telegram video/GIFV |
|---|---|---|---|---|
| Ordinary | Internal | Internal | Internal | External open |
| Ctrl | Internal | External open | External open | Internal |
| Shift | Internal | Reveal | Reveal | Reveal |
| Ctrl+Shift | Internal | Reveal | Reveal | Reveal |

With the upstream option **on**, upstream opens eligible media externally for every combination. T-Telegram opens externally for ordinary and Ctrl clicks, and reveals on either Shift combination. Shift wins here, unlike TT-003. The inversion is based on the document predicates, so a filename or colloquial “GIF” label alone does not establish routing.

**Download state matters.** A photo with a stored location dispatches immediately. A loaded photo without one takes the upstream JPEG save path, records the location on success, then dispatches. Failed save consumes the request. An unloaded photo queues a download. Its completion at lines 1681–1689 saves and opens externally even after Shift. A document without a filepath invokes `DocumentSaveClickHandler::Save(ToFile)`. Only a document already loaded in media cache has its ID queued here. The completion at 1671–1678 launches when a filepath appears. A fresh uncached document has no guaranteed post-save open from this branch. No pending record stores the original Shift intent.

**Port and verify.** Check all four gestures with the external-viewer option off and on, using a local photo, ordinary viewable document, video and GIFV. Repeat Shift for a loaded photo without a location, an unloaded photo, a cache-only document, a fresh download and a cancelled save. Verify themes, stories and non-viewer documents retain their routing. Confirm whether video external-by-default should be separately switchable and whether Shift should survive a pending download. The upstream option, playback state and save callbacks are port-sensitive. Preserve the difference between shell launching already downloaded media and the ordinary document resolver's warnings.

## Reconciled leads and open decisions

Of the eight named files, only `info/profile/info_profile_actions.cpp` has no meaningful downstream difference. No additional application file was edited relative to clone HEAD. The checkbox style and toggled signal are insufficient evidence of a separate legacy setting. Branding is the only entirely unmarked customization. Added include, condition and formatting changes belong to TT-005, including trailing whitespace at 3299 and 3316. Dependency checkout differences and the official post-tag changes are enumerated in the audit.

Before feature porting, obtain representative studio-root mappings, choose how to handle untrusted paths, settle Shift-after-download and video defaults, and specify supported profile layouts. The exact source-to-binary relationship and any lost experiments remain unproven. The existing binary is the studio's behavioral reference.

## Task 002 disposition

The accepted historical source is `0e036887dad312a06e3f5413b17d52a5845d044e`, tagged `tt-legacy-6.7.5`. The evidence and questions above describe Task 001. The following decisions govern the future port.

| ID | Approved change or disposition |
|---|---|
| TT-001 | Keep the drop-in filename. Separate display identity and profile selection where practical. Final public identity, logo and fallback policy are deferred. |
| TT-002 | Retain the enabled option default and its existing Experimental switch. Honor saved choices and omit a duplicate T-VFX control. |
| TT-003 | Copy immediately on ordinary click. Recognize paths lexically, without existence probes. Shift wins over Ctrl. |
| TT-004 | Use **Open** and **Show in Folder** for eligible selected files and directories. Retain the copying gate and construct menus without network access. |
| TT-005 | Enable separate media-gesture and video-default switches by default. Preserve Shift reveal across successful downloads, dispatch once and discard failed or cancelled actions. Choose the mechanism after inspecting target upstream code. |

Task 007B adds recognition of the configurable studio root in ordinary text. The root identifies trusted paths and has no drive-mapping role. The shared safety policy, examples, deferred design choices and separate settings, appearance and deployment milestones are in [REQUIREMENTS.md](REQUIREMENTS.md).

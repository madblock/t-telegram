# Changelog

## Task 008A · Username highlight appearance

- Added owner-style rounded padding and an independent **Username highlight color** palette with a custom editor. [Manual checks](TESTING.md#task-008-manual-acceptance)

## Task 009 · Unread private messages

- Added **Highlight unread private messages** below the username switch in **Chat highlights**. It defaults on across accounts and participates in **Restore defaults**. [Manual checks](TESTING.md#task-009-manual-acceptance)
- The user compiled and tested Task 007D and accepted path-aware word wrapping.

## Task 008 · Username mentions in group chats

- Added the default-on **Highlight mentions of my username** switch under **T-VFX customizations → Chat highlights**. Ordinary group messages and chat captions use the conversation account's primary username and show matching mentions in semibold with a theme-aware foreground and background tint. [Manual checks](TESTING.md#task-008-manual-acceptance)

## Task 007C · Context-menu actions and mouse shortcuts

- The user compiled and tested `ee45305867` and accepted Task 007C.
- Windows media and path menus show explicit actions and the mouse shortcuts available at the pointer. The preferred action appears first.

## Task 007B · Studio paths in messages

- Accepted at `e596108fb0` after the user compiled and tested automatic trusted-root recognition and its context menus.
- Added trusted-root links, Windows separator display and path-specific copying to the Windows chat view. Automatic, monospace and selected paths share one context menu. [Manual checks](TESTING.md#task-007b-manual-acceptance)

## Task 007A · Unified path and media clicks

- Added the ordinary-click path choice and independent image, video and GIF/GIFV defaults. Windows media modifiers also support eligible round messages, animated stickers, stories and other files. [Interaction matrix](CUSTOMIZATIONS.md#task-007a-windows-interactions)
- Documented the [manual offline Release link](OFFLINE_LINKING.md). Destination success remains unconfirmed.

## Task 006 · T-VFX customization settings

- Added four Windows switches and an editable trusted UNC root under **Settings → Advanced → T-VFX customizations**. Restore defaults resets just these preferences. Restored the historical Open and Show in Folder icons in chat and list menus. [Grouped Debug checks](TESTING.md#task-006-customization-settings)

## Task 004 · Upstream integration and restored customizations

- Integrated the exact qualified Telegram Desktop 7.5.3 commit with both histories intact. Ported TT-001 through TT-005 in separate commits, including display/storage separation, probe-free Windows path gestures and deferred media reveal. [Source and commit inventory](CUSTOMIZATIONS.md#task-004-port-to-telegram-desktop-753)
- The user compiled and tested the corrected Windows Debug x64 build and accepted TT-001 through TT-005. The selected-path menu and permanent Windows Debug selection diagnostic passed manual verification. [Acceptance record](TESTING.md#b02-restored-customizations)

## Task 003B · Upstream qualification and manual builds

- **Accepted for downstream development — pristine Debug x64 build successful; Release qualification pending due to memory exhaustion.** Two Release attempts failed and the second of two Debug attempts succeeded. The owner confirmed version 7.5.3 at runtime. [Qualification record](UPSTREAM_QUALIFICATION.md)
- Adopted resumable, user-run checkpoints for expensive operations and Debug x64 for incremental development. [Manual execution policy](DEVELOPMENT.md#manual-execution-policy)

## Task 003 · B01 source acquisition

- Pinned official Telegram Desktop 7.5.3 and transitioned the build checkout to its recursive source revisions. Verified the legacy archive and executable.
- Windows AppLocker blocked dependency preparation before the first stage. At that checkpoint there had been zero application build attempts. [Qualification record](UPSTREAM_QUALIFICATION.md)
- Retired the obsolete 6.7.5 build environment under the revised preservation policy. Verified all seven archived source blobs and the independent private preload. N: gained 73.72 GiB. B01 was pending at cleanup. [Cleanup inventory](UPSTREAM_QUALIFICATION.md#legacy-cleanup)

## Repository establishment

- Preserved the five recovered customizations across seven source files on upstream `dev` at `263ddc3bcf5fddfe9c383b757fcd14f98d95f4c5`, four commits after `v6.7.5`.
- Recorded the source snapshot as annotated tag `tt-legacy-6.7.5` at `0e036887dad312a06e3f5413b17d52a5845d044e`. Preserved the historical executable separately and verified its checksum.
- Established the public downstream repository, archival branch, `develop` and `main`. Retained the official upstream history, license and README. Added the public landing page, maintenance rules, requirements, build evidence and manual acceptance plan.

The snapshot is an archival milestone. Future accepted releases will receive independent T-Telegram versions alongside the exact upstream version and commit. The downstream release number and public binary remain pending.

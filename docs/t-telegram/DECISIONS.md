# Accepted decisions

| Subject | Decision and rationale |
|---|---|
| Provenance | Retain full upstream ancestry and preserve seven reviewed files on the actual clone parent. A release-tag-only snapshot would lose four genuine upstream commits and a different UI dependency pin. Keep the recorded executable metadata and digest. The immutable Git snapshot and documentation satisfy the historical recovery requirement. Legacy binaries and build environments are disposable. |
| Repository | Maintain the independent public personal repository `madblock/t-telegram`. Keep official history under `upstream`, and publish selected downstream refs to `origin`. This preserves attribution and makes future ports reviewable. |
| Promotion | Keep the archive/tag immutable, work on `develop`, and promote to `main` after user acceptance. Initial repository establishment is the one approved setup promotion. Public binaries require separate release approval. |
| Versioning | Version T-Telegram independently and identify its exact official base with each release. The historical tag identifies a snapshot, without assigning a downstream release number. |
| Build and test budget | Plan one or two builds per day at most in ordinary work. Qualify upstream first to isolate upstream failures. Favor static review, incremental builds, relevant inexpensive upstream checks and manual acceptance over synthetic frameworks. |
| B01 qualification | Accepted for downstream development — pristine Debug x64 build successful; Release qualification pending due to memory exhaustion. Debug x64 is the primary development and manual acceptance configuration. Release x64 remains the intended distribution configuration. |
| Manual execution | Codex performs implementation, static review, Git and inexpensive bounded checks. The user runs expensive or administrative operations at documented, resumable checkpoints. Preserve prepared dependencies and compatible Debug artifacts. [Execution policy](DEVELOPMENT.md#manual-execution-policy) |
| Source markers | Keep T-VFX markers near meaningful custom blocks, with stable IDs for future edits. Git records exact differences. |
| Filesystem | Remove downstream existence probes from recognition and pre-dispatch decisions. The user's experience showed these checks harm responsiveness. Use explicit gestures, lexical normalization, Shift precedence, OS dispatch and targeted confirmation. Preserve upstream protections. |
| Trusted root | A configurable, component-bounded UNC prefix recognizes ordinary message paths at the studio. The public default is `//Server2/Files/Projects/`. Preserve original text and server entities. Deployment defaults may supply another root. |
| Existing defaults | TT-002 changes an upstream option's declared default. The existing Experimental switch and stored preferences stay authoritative. Similar defaults may be considered later. |
| Media | Apply independent defaults for images, videos and GIF/GIFV. Ctrl reverses and Shift locates. Keep the click action through download and dispatch once after success. |
| Settings | Place native, persistent, application-wide controls beside Experimental under Advanced. Separate switches allow independent rollback to upstream behavior. Exclude the existing panel option. |
| Deployment | Optional revisioned, executable-adjacent JSON supplies validated defaults and supports manual reapplication. Preserve user overrides and unspecified preferences. File contents can be private. |
| Mentions | Highlight complete literal self-username mentions in semibold with the normal mention color so the active account's mentions stand out while retaining normal text behavior. |
| Private chats | Add an @ visually beside unread counts in eligible human PMs. Preserve Telegram's actual mention, notification, read and sync semantics. |
| Distribution | Windows x64 drop-in `Telegram.exe` preserves the studio's replacement workflow. Keep automatic upstream updates disabled so they cannot replace the customized executable. No custom installer or updater is planned. |
| Public identity | Retain upstream license, exception, copyrights and attribution. Finalize compliant name/logo, profile compatibility and binary credential policy before distribution. |

## Task 004 implementation choices

- Use `T-Telegram Desktop` for display and `0.1-dev` as the independent development label in About. The pinned upstream version remains 7.5.3. Keep the upstream fallback path and default downloads identity. A historical renamed roaming folder may therefore select a different profile. For acceptance, compare a disposable copy using explicit `-workdir` with ordinary upstream fallback. Choosing whether to support historical fallback automatically requires owner approval. No migration or profile scan is part of B02.
- Within the trusted root, allow direct Explorer reveal for every lexically accepted path. Limit direct file opening to the approved Windows suffix list, including the compound suffix `.bgeo.sc`. Both actions require confirmation outside the trusted root. [Path policy and suffixes](CUSTOMIZATIONS.md#task-004-port-to-telegram-desktop-753)
- B02 enabled Windows media gestures and the external video default. Multiple gestures for a pending file use the latest action in the same window. Runtime acceptance must cover successful save, cancellation, failure, passcode lock and repeated requests.

## Task 006 customization settings

The user compiled and accepted Task 006, including the native page, persistence, menu icons and existing customizations.

## Task 007A settings and click behavior

Use the [Windows interaction matrices](CUSTOMIZATIONS.md#task-007a-windows-interactions). Retain the existing application keys for monospace, selected paths, trusted root and the explicit video choice. The old media master key is inert. Keep the upstream Experimental value compatible with existing storage and remove its Windows control and routing effect. Task 007A reset the six switches and the trusted root. Task 007B adds the automatic recognition and Windows separator switches to that reset.

Keep the lexical UNC root normalization, case-insensitive component boundary, traversal checks, extension allowlist and confirmation rules. An empty root removes direct dispatch exemptions. Automatic recognition in ordinary messages is reserved for 007B.

Text boundaries and styling, profile fallback policy, deployment schema, signing, release number and final publication details remain open. See [requirements and milestones](REQUIREMENTS.md).

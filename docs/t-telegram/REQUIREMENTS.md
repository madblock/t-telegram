# Requirements

## Delivery and milestones

T-Telegram targets Windows x64 workstations in VFX and postproduction. The historical source, five recovered changes, reference executable and their evidence are recorded in [the inventory](CUSTOMIZATIONS.md) and [the audit](LEGACY_AUDIT.md). The requirements below describe the port and subsequent work. Acceptance of the recovered snapshot covers preservation only.

| Milestone | Outcome |
|---|---|
| Task 003 | Identify the latest stable official release at execution time, pin its tag, SHA and recursive dependencies, assess library/toolchain compatibility and qualify a pristine upstream build. Retain the immutable historical source and documentation. Reclaim obsolete local build material after verifying credentials, active dependencies and profile exclusions. |
| Task 004 | Port the approved legacy behavior to that qualified baseline and build the restored downstream executable. |
| Task 005 | Obtain user acceptance of the restored functionality against the documented legacy behavior and the intentional changes below. |
| Task 006 | Accepted by the user after manual compilation and testing of settings, persistence, menu icons and restored customizations. |
| Task 007A | Redesign filesystem and media preferences and apply the click matrices below. |
| Task 007B | Add automatic recognition of studio paths in ordinary messages with a default-on switch between selected path actions and ordinary-click opening. |
| Task 007C | Accepted after manual compilation and testing of the Windows media and path context menus. |
| Task 008 | Highlight literal mentions of the conversation account's username in group messages and captions. Manual acceptance pending. |
| Subsequent tasks | Add PM indicators and deployment defaults. Group implementation checkpoints to fit the build budget. |
| Distribution | Obtain final acceptance, settle branding, licensing, credential handling and packaging, then publish an accepted executable through GitHub Releases. |

Track the independent downstream version together with the exact upstream version and revision. Retain the drop-in `Telegram.exe` filename, disabled official updates and existing profile compatibility. Distribution calls for a replacement executable without a custom updater or installer. Public release numbering, name, logo, supported profile layouts and binary distribution details remain open.

## Restored behavior

| ID | Port requirement |
|---|---|
| TT-001 · Identity | Preserve drop-in replacement. Separate display branding from storage/profile selection where practical. Avoid unnecessary migrations and storage format changes. Check portable, custom working directory and roaming fallback behavior. Choose the public name/logo under applicable Telegram terms, retaining all upstream notices. Settle fallback policy at implementation. |
| TT-002 · Panel default | Hardcode the enabled default in the upstream `tabbed-panel-show-on-click` declaration. Keep the existing Experimental switch for the emoji, sticker and GIF panel. Respect persisted choices across restarts. This is a default-state customization. Other upstream defaults may be considered later. |
| TT-003 · Monospace shortcuts | Copy a recognized path on ordinary click by default. The ordinary-open setting swaps copy and open. Ctrl reverses the choice. Shift and Ctrl+Shift locate. Other monospace text keeps upstream copying. |
| TT-004 · Selected text | Offer **Open** and **Show in Folder** on the visible text of eligible selections, for files and directories. Retain the upstream copy-permission and selection gates. Construct the menu without filesystem or network access. Give these actions an independent switch. |
| TT-005 · Media | Use independent ordinary-click defaults for images (internal), videos (external) and GIF/GIFV animations (external). Ctrl selects the alternative and Shift always locates. For round messages, animated stickers, stories and other documents retain the ordinary interaction and support explicit external open and reveal where saving is permitted. |

For TT-005, carry the user's requested operation across saves and asynchronous downloads. Reveal must still reveal after completion. Dispatch once after success and zero times after cancellation or failure. Inspect the target upstream callbacks before choosing a small pending-action representation.

## Shared Windows path policy

Use lexical recognition and normalization. Rendering, ordinary copying, path recognition, menu construction and pre-dispatch decisions must avoid filesystem existence probes, including asynchronous probes. Opening a menu must never contact a server. An explicit open or reveal gesture authorizes dispatch subject to the checks below. Windows handles access, association and missing-target failures. Keep unrelated upstream safeguards.

- Treat the configured project root as a trusted, case-insensitive UNC prefix at a complete component boundary. Normalize slash direction and handle traversal components so a target escaping the root cannot acquire trusted status.
- Permit direct opening of trusted targets with approved file extensions and of unambiguous directory targets. A trailing separator expresses directory intent even when the name contains dots. Extensionless targets can be directories or files.
- Reveal any recognized target directly inside the trusted root, including production files with unlisted extensions. Ask for confirmation before opening unapproved files and before either action outside the root. Reuse applicable upstream opening safeguards. Use the OS shell APIs without invoking a custom command interpreter.
- Use the approved Windows suffix list for case-insensitive file matching, including compound suffixes. Windows handles existence and accessibility after dispatch. [Port policy](CUSTOMIZATIONS.md#task-004-port-to-telegram-desktop-753)

## Automatic recognition in ordinary messages

Recognize one or more paths beginning with the configurable studio root, including messages without monospace entities. The default `//Server2/Files/Projects/` is approved for public disclosure. The root identifies studio paths in text. Drive mapping, path translation and general-purpose URL recognition are outside this feature. Accept forward, backward and mixed separators and case differences in the UNC root. Normalize for local Windows dispatch while preserving message content, copying and entities sent to Telegram servers. Ctrl reverses the ordinary copy/open preference. Shift always reveals.

Representative file inputs, followed by normalized Windows dispatch:

```text
\\server2\Files\PROJECTS\Umka_CGF\CG\108_0070\RENDER\108_0070_v043.falling_snow\108_0070_v043.falling_snow.beauty.mov
//server2/Files/PROJECTS/Umka_CGF/CG/108_0070/RENDER/108_0070_v043.falling_snow/108_0070_v043.falling_snow.beauty.mov
\\server2\Files\PROJECTS\Umka_CGF\CG\108_0070\RENDER\108_0070_v043.falling_snow\108_0070_v043.falling_snow.beauty.mov
```

Open uses the workstation's associated player, such as QuickTime where configured. For directories, opening uses Explorer. Directory inputs and normalized dispatch:

```text
\\server2\Files\PROJECTS\Umka_CGF\CG\108_0070\RENDER\108_0070_v043.falling_snow\
//server2/Files/PROJECTS/Umka_CGF/CG/108_0070/RENDER/108_0070_v043.falling_snow/
\\server2\Files\PROJECTS\Umka_CGF\CG\108_0070\RENDER\108_0070_v043.falling_snow\
```

Keep interior dots. Whitespace terminates recognition, including inside quotes. Exclude surrounding quotes and sentence punctuation. Selected and inline monospace paths can contain spaces. Display and path-specific copying default to Windows separators. **Copy with "/"** always copies forward slashes. Ordinary selection and message copying preserve the source.

## Native customization settings

Place **Settings → Advanced → T-VFX customizations** beside Experimental. Share the application-wide preferences across accounts. Monospace shortcuts and selected path actions start on. Opening paths on ordinary click starts off. Keep the editable trusted root. Media modifiers are always available on Windows. The three media switches supersede Experimental external viewing. Restore defaults clears only the current T-VFX preferences. Keep the emoji/sticker/GIF panel setting in Experimental. Automatic recognition sits above ordinary-click opening. Windows separator display sits below it. Both switches default on and participate in Restore defaults. Chat highlights follows Media opening. Both username and unread private message highlights default on and participate in Restore defaults.

## Appearance

- **Self-username highlighting.** In groups, supergroups and forum topics, highlight parsed literal mentions matching the active account's complete @username case-insensitively. Exclude ID-based mentions, code text and ordinary words. Preserve clicks, selection, editing, copy and message content. Use semibold text and owner badge padding with rounded corners. **Username highlight color** defaults to red, persists across accounts and stays independent of the application accent.
- **Unread private chat indicator.** Display an additional @ beside the ordinary unread count in human-to-human private chats, including muted chats, archives and all folders. Exclude bots, Saved Messages, zero unread and manual-unread-only chats. Preserve group/channel behavior. This is presentation only. Leave actual mentions, navigation, notifications, counters, read state and synchronization intact.

## Deployment defaults

An optional JSON deployment file named `t-telegram.defaults.json` beside `Telegram.exe` may supply proxy settings and the trusted studio root. Apply once per newly encountered configuration revision and allow deliberate manual reapplication. Preserve later user choices, unspecified settings and sessions. Validate the entire configuration before changing any preference. Reject invalid input atomically, keep sensitive fields out of logs and operate normally if the file is absent. Only fictional values belong in a public `t-telegram.defaults.example.json`. Schema, revision representation and application mechanism remain open.

# Manual acceptance checks

Tasks 001 and 002 established the historical preservation baseline. The milestone coverage below lists the broader manual test plan.

## B02 restored customizations

The user compiled and tested the corrected Windows Debug x64 build and accepted TT-001 through TT-005. Recognized selected paths offer **Open** and **Show in Folder**. **Copy debug info** works for recognized paths and ordinary selections. [Build result](BUILD.md#b02-manual-incremental-debug-build)

In Windows Debug, select ordinary words or a path in a chat and choose **Copy debug info**. The JSON includes the menu owner, visible and clipboard text, and whether the path parser recognized the selection, rejected it, or was never called. When called, its exact input, UTF-8 bytes and normalized result are included.

For an identified message the report includes the chat type, forum flag, message and media kind, document MIME type when available, and message entity count. Compare the selected entity count and generated clipboard HTML with the literal tag-like text flags. Telegram entities preserve formatting such as bold or code. They do not identify which markup syntax the author typed. Keep this Windows Debug diagnostic available permanently and extend the report when useful. Release builds exclude it.

Regression checks for later changes to the menu or parser:

1. In a regular chat, put a plain-text UNC path on the middle line of a three-line message. Select that line, right-click within it and check for **Open** and **Show in Folder** alongside **Copy Selected Text**. Repeat with the line ending included. Selecting either neighboring line together with the path should hide both path actions.
2. In a regular chat and a replies thread, select a complete absolute path to a benign file containing spaces. Right-click inside the highlight. Verify **Open** opens that file and **Show in Folder** selects it in Explorer. Repeat with a directory ending in a backslash. For a path used as the label of a hyperlink, verify the action targets the visible path.
3. On the trusted share, try a mixed-case approved suffix such as `.BGeO.Sc` and a production project file with an unlisted suffix. Both should reveal directly. Only the approved file should open without confirmation. Outside the trusted root, both actions should ask first.
4. Compare reports for a recognized path and ordinary words in the same chat, then for a formatted selection and a photo caption. Try literal `<b>` tags as plain text. Check that the selected-text diagnostic is absent for whole-message selection and copy-restricted content. A syntactically valid missing path should still offer **Open** and **Show in Folder**.

## Task 006 customization settings

The user compiled and tested Task 006 and accepted the settings page, persistence, context menu icons and existing customizations.

## Task 007A grouped Debug acceptance

The first manual Debug x64 build reported a missing `Platform::IsWindows()` declaration in five translation units. Each now directly includes the platform-info header. The user compiled the corrected Debug x64 application at `985966ea9a` and accepted its settings and interactions.

1. Confirm the six switches, trusted root, labels and descriptions in light and dark themes. Check that the old Experimental viewer control is gone and the emoji/sticker/GIF panel option still works.
2. Exercise the [click matrices](CUSTOMIZATIONS.md#task-007a-windows-interactions) with both path defaults. Include plain monospace, a trusted path, a sibling UNC root and an unlisted suffix. Toggle monospace and selected menus separately. Check both icons, copy restrictions and Debug selection info.
3. Independently invert each viewer preference. Exercise a photo, image file, ordinary video, file attachment, animated GIF and MP4 GIFV. Try ordinary, Ctrl, Shift and Ctrl+Shift on cached and uncached assets. Verify the saved file selected in Explorer is the clicked asset.
4. Check normal round playback and seeking, sticker set/effect clicks, story opening and navigation, and ordinary document handling. Try modifiers on each. Check protected messages, TTL media, live stories and stories without download rights. Verify warning prompts on an unfamiliar document type.
5. Change modifiers and settings while a save is pending. Cancel once, interrupt a download, retry and repeat a click. Check for zero dispatch after failure/cancel and one requested action after success. Lock the app before completion.
6. Switch accounts, restart and restore defaults. Confirm the pre-existing video preference and custom root survive the upgrade, an old disabled media master has no effect, and unrelated settings survive reset.

## Task 009 manual acceptance

1. Receive and read a private message in the main list, a custom folder and the expanded archive. Include muted and pinned chats. Check the @ follows the number and leaves the collapsed archive unchanged.
2. Compare bots, Saved Messages, manual unread marks and real group mentions. Check reactions and large counts in wide and narrow rows.
3. Toggle **Highlight unread private messages** with two accounts, restart with it off and restore defaults. Check immediate repaint, unchanged counts and normal mention navigation.

## Task 008 manual acceptance

1. In a group, supergroup and forum topic, compare a mixed-case self-mention with a longer username, another username, a display name, an ID mention and inline code. Verify that only the self-mention gains semibold weight, a contrasting foreground and a tinted background. Check that the tint never exposes a spoiler. Include a photo caption. Check private chats and broadcast channels for ordinary links.
2. In light and dark themes, check incoming and outgoing bubbles, partial selection, copying, clicking, bold text and a spoiler before and after reveal. Include a trusted path in the same message and check copy restrictions in a protected group.
3. Keep a group visible while toggling **Highlight mentions of my username** or changing the account username. Check a second account with another username and an account without one. Restart with the switch off, then use **Restore defaults**.
4. Compare the owner badge corners and padding with mentions beside punctuation, adjacent mentions and both line ends. Resize through a wrapped username and change font size and display scale. Check clicks and exact copied text at each edge.
5. Under **Chat highlights**, try **Username highlight color** swatches and the custom editor. Verify immediate changes in light, dark and custom themes, independent of accent changes. Check the disabled palette, retained choice after restart and account switch, and red after reset.
6. In Windows Debug, verify the chosen and effective colors. Select part of a mention, several mentions and nearby plain text. Check the mention details and existing path fields in **Copy debug info**. The action remains excluded from Release.

## Task 007C manual acceptance

The user compiled and tested `ee45305867` and accepted the context menus and shortcuts.

1. Change the image, video and GIF preferences independently and reopen each menu. Try ordinary media, file attachments and individual album tiles in a chat, a reply and pinned messages. Select the nonpreferred viewer with Shift held.
2. Check Ctrl-LMB and Shift-LMB on a round video, animated sticker and downloadable story. Open a file from cache, locate a fresh download, then cancel a fresh request. Only successful completion should launch or reveal anything. Verify protected content has no export actions.
3. Compare a recognized path in text and a caption, an inline monospace path and a manually selected path. Toggle ordinary Open and Windows separators. Check both clipboard formats, a single path action group and Windows Debug **Copy debug info**.
4. Right-click a caption, a download control and the open viewer. Check that hints match the control under the pointer and that Locate selects the intended file in Explorer.

## Task 007D manual acceptance

The user compiled and tested `66db1067c5` and accepted path-aware word wrapping.

1. Resize a chat with two trusted paths in a sentence and a photo caption. Try both separator preferences, mixed slashes and inline code. Check the UNC pair, complete components and an oversized folder and filename. Compare ordinary URLs, usernames and non-path code.
2. Click the first and last lines of a wrapped path. Repeat the 007B modifier, menu, selection, copy and protected-message checks below.

## Task 007B manual acceptance

The user compiled and tested `e596108fb0` and accepted trusted-root recognition and its context menus.

1. In a message and a photo caption, try two trusted paths, mixed case and separators, internal dots and surrounding quotes or parentheses. Check whitespace termination, a sibling root, traversal, an existing hyperlink and a spoiler.
2. On automatic and inline monospace paths, try ordinary click, Ctrl, Shift and Ctrl+Shift with both ordinary-click defaults. Check direct reveal and the existing Open confirmation for an unlisted suffix.
3. Right-click a path with and without a selection in a chat and a replies thread. Check one Open, Show in Folder and **Copy with "/"**. Compare path copying and partial **Copy Selected Text** against the original mixed text. Try non-path code, a selected path with spaces and a protected message.
4. Toggle each path setting, edit and clear the trusted root, switch accounts, restart and restore defaults. In Debug compare original, displayed, clipboard and dispatch values and selection overlap in **Copy debug info**.

## Milestone coverage

| Area | Manual exercise and expected result |
|---|---|
| TT-001 · Identity | Replace the executable in a disposable copy of each supported layout. Verify account continuity, working directory, downloads, tray, About, footer link and version resource. Exercise writable portable, explicitly selected and roaming fallback layouts. Record which layouts the user accepts. |
| TT-002 · Panel | Start a fresh profile. Hover should leave the panel closed, click should open it in chat and in the attachment web view. Disable the existing Experimental option, restart, and check the saved choice. Verify a pre-existing off choice survives replacement. |
| TT-003 · Monospace | Verify both path defaults, precedence and upstream copy fallback with the Task 007A matrix above. |
| TT-004 · Selected text | Place the pointer inside and outside an exact or partial selection. Try expanded text, spaces, a directory, a missing path and copy-restricted content. Check **Open** and **Show in Folder** only for eligible selections. Each acts on the intended target. Disabling only this feature removes the entries. |
| Shared path policy | With an offline test share, render, copy and open the menu while observing for network/file probes and stalls. Exercise a trusted file of an approved type, dotted directory with trailing separator, extensionless target, unapproved extension, sibling prefix, traversal and an outside-root target. Confirm direct dispatch or confirmation under the agreed policy. Cancel a prompt and verify no dispatch. |
| TT-005 · Media | Exercise the Task 007A matrix and each independent viewer default, including GIFV and attachments. |
| TT-005 · Completion | Repeat open and reveal with an existing file, loaded photo without location, unloaded photo, cache-only document and fresh download. Change modifier state while waiting. The original action runs once after success. Failed or cancelled downloads/saves dispatch nothing. Check themes, stories and ordinary document resolver routes. |
| Automatic studio paths | Exercise the file and dotted-directory examples in [requirements](REQUIREMENTS.md), mixed separators, case variants, adjacent punctuation, multiple paths and a similarly named sibling root. Verify normalized UNC targets and OS associations. Check original content, copied text and sent entities. Use the Task 007B acceptance checks above. |
| Customization page | Verify navigation from Advanced beside Experimental. Start fresh, toggle each control independently, edit the root, switch accounts and restart. Check persistence, immediate application where practical and upstream behavior on disable. The existing panel switch appears only in Experimental. |
| Username highlighting | In groups, supergroups and forum topics, compare case variants of the active username, longer names, another account, code and ID-based mentions. Verify only complete parsed self-mentions highlight. Inspect light/dark themes, clicks, selection, editing and copying. |
| Private chat indicator | Compare human PMs with unread messages, muted PMs, archive and other folders against bots, Saved Messages, zero unread and manual-unread-only chats. Check group/channel mention badges. Toggle the feature and confirm counts, notifications, navigation, sync and read state retain their upstream behavior. |
| Deployment defaults | Use fictional disposable revisions. Exercise absent, new, repeated, changed, manually reapplied and invalid JSON. Verify atomic validation, proxy/root values, omitted settings, later user choices, preserved sessions and redacted logs. |
| Distribution | At a separately authorized release checkpoint, verify Windows x64 filename and drop-in behavior, effective disabled auto-update, branding, license notices, accepted version and credential-reviewed payload. |

Task 003 qualifies pristine upstream first. Task 005 covers the restored feature set. Schedule the remaining checks with their implementing milestones and obtain final acceptance before distribution.

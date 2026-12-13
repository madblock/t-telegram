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

Run these checks at the next authorized incremental Windows Debug x64 build.

1. Open **Settings → Advanced → T-VFX customizations** beside Experimental. On a fresh profile verify four enabled switches and the default `//Server2/Files/Projects/`.
2. Turn monospace shortcuts off and verify Ctrl and Shift copy. Toggle selected path actions independently in chat and replies. With the switch on, both actions have icons. **Copy debug info** stays available for eligible ordinary and path selections with the switch off.
3. With Experimental external viewing off, compare ordinary, Ctrl and Shift clicks on a photo and a video. Turn video inversion off, then turn media shortcuts off and back on. Check the inactive video switch retains its choice. Repeat with Experimental external viewing on, including an uncached document.
4. Save an offline UNC root with mixed separators. Check case-insensitive child matching, a similarly named sibling, a traversal component and a malformed root. Invalid input must keep the previous setting. An empty root should prompt for both actions on recognized paths. Cancel prompts to avoid dispatch.
5. Switch accounts and restart. Verify the saved choices, then restore defaults and confirm that all four switches and the original root return while Experimental choices keep their values.

## Milestone coverage

| Area | Manual exercise and expected result |
|---|---|
| TT-001 · Identity | Replace the executable in a disposable copy of each supported layout. Verify account continuity, working directory, downloads, tray, About, footer link and version resource. Exercise writable portable, explicitly selected and roaming fallback layouts. Record which layouts the user accepts. |
| TT-002 · Panel | Start a fresh profile. Hover should leave the panel closed, click should open it in chat and in the attachment web view. Disable the existing Experimental option, restart, and check the saved choice. Verify a pre-existing off choice survives replacement. |
| TT-003 · Monospace | Exercise left/middle clicks on Code and Pre text, including a benign file with spaces, a directory, missing/unreachable target and non-path text. Ordinary click copies immediately, Ctrl opens, Shift and Ctrl+Shift reveal. Check clipboard contents after each action and upstream copy behavior when disabled. |
| TT-004 · Selected text | Place the pointer inside and outside an exact or partial selection. Try expanded text, spaces, a directory, a missing path and copy-restricted content. Check **Open** and **Show in Folder** only for eligible selections. Each acts on the intended target. Disabling only this feature removes the entries. |
| Shared path policy | With an offline test share, render, copy and open the menu while observing for network/file probes and stalls. Exercise a trusted file of an approved type, dotted directory with trailing separator, extensionless target, unapproved extension, sibling prefix, traversal and an outside-root target. Confirm direct dispatch or confirmation under the agreed policy. Cancel a prompt and verify no dispatch. |
| TT-005 · Media | Use a photo, viewable non-video document, video and GIFV. Try ordinary/Ctrl/Shift/Ctrl+Shift with the upstream external viewer on and off, then toggle each downstream option independently. Compare with the [legacy matrix](CUSTOMIZATIONS.md). With both switches enabled, Shift always reveals, Ctrl externally opens ordinary eligible media and the video default follows its separate policy. |
| TT-005 · Completion | Repeat open and reveal with an existing file, loaded photo without location, unloaded photo, cache-only document and fresh download. Change modifier state while waiting. The original action runs once after success. Failed or cancelled downloads/saves dispatch nothing. Check themes, stories and ordinary document resolver routes. |
| Automatic studio paths | Exercise the file and dotted-directory examples in [requirements](REQUIREMENTS.md), mixed separators, case variants, adjacent punctuation, multiple paths and a similarly named sibling root. Verify normalized UNC targets and OS associations. Check original content, copied text and sent entities. Finalize ordinary click, styling and boundaries before acceptance. |
| Customization page | Verify navigation from Advanced beside Experimental. Start fresh, toggle each control independently, edit the root, switch accounts and restart. Check persistence, immediate application where practical and upstream behavior on disable. The existing panel switch appears only in Experimental. |
| Username highlighting | In groups, supergroups and forum topics, compare case variants of the active username, longer names, another account, code and ID-based mentions. Verify only complete parsed self-mentions highlight. Inspect light/dark themes, clicks, selection, editing and copying. |
| Private chat indicator | Compare human PMs with unread messages, muted PMs, archive and other folders against bots, Saved Messages, zero unread and manual-unread-only chats. Check group/channel mention badges. Toggle the feature and confirm counts, notifications, navigation, sync and read state retain their upstream behavior. |
| Deployment defaults | Use fictional disposable revisions. Exercise absent, new, repeated, changed, manually reapplied and invalid JSON. Verify atomic validation, proxy/root values, omitted settings, later user choices, preserved sessions and redacted logs. |
| Distribution | At a separately authorized release checkpoint, verify Windows x64 filename and drop-in behavior, effective disabled auto-update, branding, license notices, accepted version and credential-reviewed payload. |

Task 003 qualifies pristine upstream first. Task 005 covers the restored feature set. Schedule the remaining checks with their implementing milestones and obtain final acceptance before distribution.

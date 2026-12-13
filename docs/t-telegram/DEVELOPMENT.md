# Downstream development

Use `H:\TBuild\tdesktop` for development and build entry points. Git reports the same checkout at `N:\TBuild\tdesktop`. The output and prepared dependencies share N: capacity. Preserve the alias, directory layout and incremental artifacts that the selected build can use. See [the Windows build guide](BUILD.md) and [repository-wide coding guidance](../../AGENTS.md).

## Working on an approved task

Start with Git status, recent relevant commits and the last recorded result. Reuse completed investigations. Read the documentation and source needed for the current change. Reserve historical, dependency and repository audits for work that actually depends on them.

Prefer small changes in existing `.cpp` files to preserve incremental builds. Review the normal entry points and the Git diff. Add a focused test when it covers a concrete regression that source review or existing checks would miss. Stage intended paths explicitly and keep independent changes in separate commits. Routine Git operations within an approved task, including publication to `origin/develop`, need no repeated task-level approval.

Keep the handoff short. Record the change, verification, any remaining issue and the next manual check.

## Branches and releases

| Ref or remote | Use |
|---|---|
| `upstream` | Read official Telegram Desktop history. Never push here. Local `dev` retains the original upstream checkout. |
| `origin` | Personal public repository [madblock/t-telegram](https://github.com/madblock/t-telegram). |
| `archive/legacy-6.7.5`, `tt-legacy-6.7.5` | Immutable historical source and its annotated tag. |
| `develop` | Active downstream implementation and documentation. |
| `main` | Accepted downstream baseline. Task 002 authorizes initial documentation/setup only. Subsequent promotion requires user acceptance. |

Retain upstream ancestry. Never force-push, rewrite the archive, perform destructive Git cleanup, discard unreviewed working changes, include unrelated paths through blanket staging, or publish a release without authorization. Push only named refs. Exclude real deployment settings, API/proxy credentials, profile/session data, caches and generated artifacts. Review each outgoing diff. A source publication check and a binary distribution review are separate gates.

## Legacy preservation and cleanup

The immutable 6.7.5 commit, archive branch, annotated tag and project records are the historical baseline. The seven source blobs are sufficient for recovery. The legacy executable, dependency tree and generated build environment may be retired.

Before cleanup, verify the archived blobs, validate the private credential preload independently of the old cache and compare packages with the pinned release recipes. Inventory measured sizes and check file locks. Select individual build paths under the physical N: root. Exclude runtime directories, logs, user settings, MSYS homes and Git history. Check downloaded dependency checkouts for local changes before retiring their contents. Preserve reusable packages and active incremental artifacts. Record the eligible bytes, actual volume delta and exceptions. [B01 inventory](UPSTREAM_QUALIFICATION.md#legacy-cleanup)

## Manual execution policy

Full application builds are manual. For routine Debug x64 validation, use the existing Visual Studio solution and build the Telegram project incrementally. The user reports the build result and the affected behavior. [Windows build guide](BUILD.md#incremental-debug-x64)

Preserve configured dependencies, intermediate files and build outputs. Keep clean builds, reconfiguration, dependency preparation, large downloads, toolchain changes, packaging and administrative operations at explicit manual checkpoints. Use a script or diagnostic log when the operation needs one. Keep machine-specific evidence and private build inputs local.

Reserve compilation benchmarks and memory tuning for a practical performance or build problem. Release qualification and binary publication require separate approval.

## Marking source changes

For future custom source blocks, identify the purpose and the stable ID from the customization inventory. Preserve historical markers in the archive. One block marker and an end marker are sufficient where boundaries need identifying.

```cpp
// T-VFX TT-003 Monospace path shortcuts

// T-VFX end
```

Avoid per-line markers and large commented-out upstream implementations. The Git diff is the authoritative record.

## Local-only material

Keep the B01 credential preload in `out/B01/build-credentials.cmake`. Downstream worktrees can use the ignored `.t-telegram-local/build-credentials.cmake`. Keep locally generated downstream staging material under `.t-telegram-local/` or the existing ignored `out/`. The filename is a convention for private inputs, not an automatic loader. Keep test profiles under this local-only workspace or outside the checkout. Root portable `tdata/` and upstream `Telegram/tdata/` are ignored. Never inspect a production profile for a development task. Keep the real executable-adjacent `t-telegram.defaults.json` private. A future tracked `t-telegram.defaults.example.json` must use fictional data.

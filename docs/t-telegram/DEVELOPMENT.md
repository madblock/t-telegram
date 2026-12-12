# Downstream development

Use `H:\TBuild\tdesktop` for development and build entry points. Git reports the same checkout at `N:\TBuild\tdesktop`. The output and prepared dependencies share N: capacity. Preserve the alias, directory layout and incremental artifacts that the selected build can use. See [the legacy environment](BUILD.md) and [repository-wide coding guidance](../../AGENTS.md).

## Working on an approved task

1. Read the applicable requirements, customization inventory, audit and acceptance checks. Confirm the branch, index, working-tree changes and dependency state before editing.
2. Work on `develop` within the assigned scope. Prefer a small maintainable port using the target version's existing UI, storage and routing. Minimize divergence, formatting churn and unrelated refactoring. Preserve user work.
3. Review the diff, stage intended paths explicitly and commit independent changes separately. Keep the requirements, decisions, inventory, build record, changelog and test status current as applicable.
4. Report the exact revisions, build/test evidence, uncertainties and remaining manual checks. Stop at the assigned milestone.

During an approved task the agent may inspect Git state and history, fetch relevant upstream refs, edit in-scope files, commit locally, push `develop` to `origin`, inspect remote state and run specifically authorized builds/tests. These routine operations need no repeated task-level approval.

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

## Compilation and acceptance

Plan for approximately one or two application builds a day on the studio workstation. Group related changes into explicit checkpoints. Agree the exact configuration before building. The upstream guide gives Debug instructions. The historical Release binary is evidence, not standing authorization for a Release build.

Use static review and focused manual acceptance first. Use directly relevant existing upstream tests where inexpensive. Avoid new synthetic frameworks, a build after each edit, and unnecessary changes to widely included headers. Preserve compatible incremental artifacts and record the reason for retiring an obsolete configuration. Diagnose failures before retrying. Follow the upstream stop-and-wait instruction for locked PDB or executable outputs.

Record the exact Git revision, toolchain/configuration, elapsed build time, result and manual verification in the project documentation. Keep pristine upstream qualification separate from the downstream port. Use disposable profiles in approved tests. User acceptance gates production promotion, version assignment and public binary publication.

## Marking source changes

For future custom source blocks, identify the purpose and the stable ID from the customization inventory. Preserve historical markers in the archive. One block marker and an end marker are sufficient where boundaries need identifying.

```cpp
// T-VFX TT-003 Monospace path shortcuts

// T-VFX end
```

Avoid per-line markers and large commented-out upstream implementations. The Git diff is the authoritative record.

## Local-only material

Keep the B01 credential preload in `out/B01/build-credentials.cmake`. Downstream worktrees can use the ignored `.t-telegram-local/build-credentials.cmake`. Keep locally generated downstream staging material under `.t-telegram-local/` or the existing ignored `out/`. The filename is a convention for private inputs, not an automatic loader. Keep test profiles under this local-only workspace or outside the checkout. Root portable `tdata/` and upstream `Telegram/tdata/` are ignored. Never inspect a production profile for a development task. Keep the real executable-adjacent `t-telegram.defaults.json` private. A future tracked `t-telegram.defaults.example.json` must use fictional data.

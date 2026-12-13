# Downstream development

Use `H:\TBuild\tdesktop` for development and build entry points. Git reports the same checkout at `N:\TBuild\tdesktop`. The output and prepared dependencies share N: capacity. Preserve the alias, directory layout and incremental artifacts that the selected build can use. See [the Windows build guide](BUILD.md) and [repository-wide coding guidance](../../AGENTS.md).

## Working on an approved task

1. Read the applicable requirements, customization inventory, audit and acceptance checks. Confirm the branch, index, working-tree changes and dependency state before editing.
2. Work on `develop` within the assigned scope. Prefer a small maintainable port using the target version's existing UI, storage and routing. Minimize divergence, formatting churn and unrelated refactoring. Preserve user work.
3. Review the diff, stage intended paths explicitly and commit independent changes separately. Keep the requirements, decisions, inventory, build record, changelog and test status current as applicable.
4. Report the exact revisions, build/test evidence, uncertainties and remaining manual checks. Stop at the assigned milestone.

During an approved task the agent may inspect Git state and history, fetch relevant upstream refs, edit in-scope files, commit locally, push `develop` to `origin`, inspect remote state and perform inexpensive verification under the manual execution policy. These routine operations need no repeated task-level approval.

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

Codex normally works without elevation. It owns source investigation, implementation, static analysis, Git, documentation and lightweight verification. A targeted translation-unit or module compile is appropriate only when its scope and low cost can be established beforehand. Check the target graph and command for dependent rebuilds, automatic configuration and linking. If the operation could build the application, regenerate substantial dependencies or perform an expensive link, hand it to the user.

Full application builds, dependency preparation, large downloads, toolchain installation, clean rebuilds, expensive linking or packaging, and operations requiring administrator rights use a manual checkpoint. This applies to retries after memory exhaustion too. Group changes into the ordinary budget of one or two application builds a day. Use Debug x64 for development and acceptance. Release x64 is a separate distribution checkpoint.

1. Prepare a local `.cmd` or PowerShell script with verified absolute paths and its own environment initialization. Validate the intended revision, branch, dependencies, configuration and output paths as relevant. Check locks and, where practical, log free disk space, available RAM and commit capacity. Honor the repository build reservation before a configure or compile. State the operation, expected outputs, success indicators and whether elevation is necessary and why. Use an authorized user shell where host policy requires it. Respect AppLocker and sandbox restrictions.
2. Use the primary checkout's ignored `out/<checkpoint>/` directory. Keep stage-numbered scripts alongside `manual-stage-NN-diagnostics.log` and native command output. Give each attempt its own directory or unique filenames so retries preserve earlier evidence. Capture start and end times with timezone, revision, configuration, commands with sensitive arguments redacted, exit codes and explicit completion status. Keep machine-specific scripts and logs local. Read private values from local inputs, suppress echoing them, and restrict publication to reviewed, sanitized summaries or reusable templates.
3. Leave a local handoff identifying the exact script and log paths, working directory, invocation, elevation requirement, preflight conditions, expected result and what to verify or do on failure. Link the checkpoint directory from the milestone record. Stop for manual execution. The user can close Codex. Resume only after the user reports the outcome, without polling, waiting on the process or automatically retrying it.
4. In a new session, read the milestone record, inspect the saved handoff and logs, verify the revision, exit status, artifacts and manual observations, and record which evidence came from the user. For B01, start with `H:\TBuild\tdesktop\out\B01` and its `old` subdirectory. [B01 evidence and log names](UPSTREAM_QUALIFICATION.md#manual-qualification-evidence)

Preserve compatible incremental artifacts and diagnose failures before arranging another checkpoint. Respect output locks and use disposable profiles in approved tests. User acceptance gates production promotion, version assignment and public binary publication.

## Marking source changes

For future custom source blocks, identify the purpose and the stable ID from the customization inventory. Preserve historical markers in the archive. One block marker and an end marker are sufficient where boundaries need identifying.

```cpp
// T-VFX TT-003 Monospace path shortcuts

// T-VFX end
```

Avoid per-line markers and large commented-out upstream implementations. The Git diff is the authoritative record.

## Local-only material

Keep the B01 credential preload in `out/B01/build-credentials.cmake`. Downstream worktrees can use the ignored `.t-telegram-local/build-credentials.cmake`. Keep locally generated downstream staging material under `.t-telegram-local/` or the existing ignored `out/`. The filename is a convention for private inputs, not an automatic loader. Keep test profiles under this local-only workspace or outside the checkout. Root portable `tdata/` and upstream `Telegram/tdata/` are ignored. Never inspect a production profile for a development task. Keep the real executable-adjacent `t-telegram.defaults.json` private. A future tracked `t-telegram.defaults.example.json` must use fictional data.

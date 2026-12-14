# Offline Release linking on Windows x64

The manual scripts in the build checkout's ignored folder `out\offline-link` stage an already compiled Release and link it on a second workstation. The inventory and tool preflight were checked. A successful destination link and application acceptance are pending.

## Prepare and transfer

Use a completed Release x64 compile with its matching generated project, compiler and resource tracking logs, object files, dependency archives, compiler PDBs, resource, application manifest, matching widget helper and ANGLE DLL. The current input set occupies about 33.63 GiB before installer files. Use local NTFS storage with room for outputs, temporary files and a page file.

From the source checkout, use Python 3.11 or later. Choose a new directory on a transfer drive with sufficient free space. Drive letters below are examples.

~~~cmd
python -x out\offline-link\prepare-offline-link.cmd --inventory
python -x out\offline-link\prepare-offline-link.cmd --package D:\TLink
~~~

The script records sizes, source diagnostics and response files locally. Transfer the completed package directory, including its manifests and hashes. Keep it private. Objects can contain compiled application credentials. Profiles, source configuration, build logs and the original source tree belong outside the transfer.

## Install the matching tools offline

The inspected build used the x64-hosted v143 toolset directory 14.44.35207, LINK 14.44.35230.0 and Windows SDK 10.0.26100.0. An existing matching Build Tools installation can be passed directly to the runner. For a fresh workstation use the fixed VS 2026 18.12.2 Build Tools bootstrapper on a connected machine and prepare the layout once.

~~~cmd
vs_BuildTools.exe --layout D:\BTLayout --lang en-US --add Microsoft.VisualStudio.Component.VC.14.44.17.14.x86.x64 --add Microsoft.VisualStudio.Component.Windows11SDK.26100
~~~

Copy the whole layout to the destination. From an elevated Command Prompt install offline.

~~~cmd
D:\BTLayout\vs_BuildTools.exe --noweb --wait --passive --norestart --installPath C:\TLinkTools --add Microsoft.VisualStudio.Component.VC.14.44.17.14.x86.x64 --add Microsoft.VisualStudio.Component.Windows11SDK.26100
~~~

Use a suitably licensed build device. [Microsoft offline installation guide](https://learn.microsoft.com/en-us/visualstudio/install/install-visual-studio-in-offline-environment)

## Link and return

Run from a normal Command Prompt with the package on a writable drive. The optional first command checks the package and installed tools. The second runs the same checks and invokes LINK.

~~~cmd
D:\TLink\link-release.cmd C:\TLinkTools --check
D:\TLink\link-release.cmd C:\TLinkTools
~~~

Each invocation creates its own folder under `TLink\runs`. Inspect `run.log`, `link.stdout.log`, `link.stderr.log` and the final exit code. Diagnostics include memory, commit and available disk space. On success both LINK and the runner exit with zero. The runner verifies the EXE, PDB, import library and export file, extracts embedded manifest resource #1, and places the matching widget helper and ANGLE DLL in their runtime locations. Review any symbol warnings before accepting an output.

Return the successful run's complete `Release` directory to a separate local staging folder. Keep `Telegram.exe`, the matching `Telegram.pdb`, `modules\x64\TelegramWidgetHelper.exe` and `modules\x64\d3d\d3dcompiler_47.dll` together. Compare SHA-256 digests before and after transfer. Retain the run diagnostics, embedded manifest and intermediate `.lib` and `.exp` with local build evidence. Application testing, replacement of an installed executable and distribution are separate manual steps.

For a subsequent Release, finish compiling that revision first, rerun inventory and stage a fresh package. The current preparer checks the inspected project's fingerprint and tracking records. If project generation, inputs, post-build steps or the toolset change, update the local preparation recipe against that build before staging. Reuse a matching installer layout. Keep generated packages and machine-specific recipes out of Git.

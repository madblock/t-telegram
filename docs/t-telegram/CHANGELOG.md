# Changelog

## Task 003 · B01 source acquisition

- Pinned official Telegram Desktop 7.5.3 and transitioned the build checkout to its recursive source revisions. Verified the legacy archive and executable.
- Windows AppLocker blocked dependency preparation before the first stage. B01 remains open with zero application build attempts. [Qualification record](UPSTREAM_QUALIFICATION.md)
- Retired the obsolete 6.7.5 build environment under the revised preservation policy. Verified all seven archived source blobs and the independent private preload. N: gained 73.72 GiB. B01 remains pending. [Cleanup inventory](UPSTREAM_QUALIFICATION.md#legacy-cleanup)

## Repository establishment

- Preserved the five recovered customizations across seven source files on upstream `dev` at `263ddc3bcf5fddfe9c383b757fcd14f98d95f4c5`, four commits after `v6.7.5`.
- Recorded the source snapshot as annotated tag `tt-legacy-6.7.5` at `0e036887dad312a06e3f5413b17d52a5845d044e`. Preserved the historical executable separately and verified its checksum.
- Established the public downstream repository, archival branch, `develop` and `main`. Retained the official upstream history, license and README. Added the public landing page, maintenance rules, requirements, build evidence and manual acceptance plan.

The snapshot is an archival milestone. Future accepted releases will receive independent T-Telegram versions alongside the exact upstream version and commit. The downstream release number and public binary remain pending.

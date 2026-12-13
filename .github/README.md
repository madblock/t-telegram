# T-Telegram

Unofficial Windows x64 customization of Telegram Desktop for VFX and postproduction workflows.

**Project status.** The five restored customizations are ported to the qualified Telegram Desktop 7.5.3 source. The unofficial `0.1-dev` build awaits B02 Debug x64 compilation and manual acceptance. Release x64 qualification and public distribution are pending. [Port inventory](../docs/t-telegram/CUSTOMIZATIONS.md#task-004-port-to-telegram-desktop-753)

## Historical source

The original clone used upstream `dev` at `263ddc3bcf5fddfe9c383b757fcd14f98d95f4c5`, four commits after official `v6.7.5` (`ca3eb7dca4fbbe0ec12df8145c13157f245535e1`). The seven recovered files are preserved at `0e036887dad312a06e3f5413b17d52a5845d044e`. [Annotated archival tag](https://github.com/madblock/t-telegram/tree/tt-legacy-6.7.5)

| ID | Recovered behavior |
|---|---|
| TT-001 | Displays the historical T-Telegram Desktop name. |
| TT-002 | Opens the emoji, sticker and GIF panel by click by default. |
| TT-003 | Adds open and Explorer reveal gestures to monospace paths. |
| TT-004 | Adds open and reveal actions to selected text resolving to a path. |
| TT-005 | Adds media opening and reveal shortcuts and opens video/GIFV externally by default. |

The intended distribution is a drop-in `Telegram.exe` with official automatic updates disabled. The historical executable is documented by its version and SHA-256. Final branding, logo, downstream version and binary distribution details await release review.

## Planned work

The port will remove existence probes from path recognition and preserve reveal requests through downloads. Later features include a native T-VFX settings page, configurable recognition of studio paths in ordinary text, self-username highlighting, unread private-chat indicators and external deployment defaults.

[Requirements and roadmap](../docs/t-telegram/REQUIREMENTS.md) · [Legacy inventory](../docs/t-telegram/CUSTOMIZATIONS.md) · [Audit](../docs/t-telegram/LEGACY_AUDIT.md) · [Development](../docs/t-telegram/DEVELOPMENT.md) · [Legacy build](../docs/t-telegram/BUILD.md) · [Manual acceptance](../docs/t-telegram/TESTING.md)

## Upstream and licensing

Based on Telegram Desktop by the Telegram Desktop Authors. Upstream distributes the code under the GNU GPL version 3 or later with an OpenSSL linking exception. The original notices and third-party attributions are retained. [Official upstream repository](https://github.com/telegramdesktop/tdesktop) · [Upstream README](../README.md) · [License](../LICENSE) · [Legal notices](../LEGAL)

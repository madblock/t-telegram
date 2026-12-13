/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

#include "core/application.h"
#include "core/core_settings.h"

namespace TVfx {

inline constexpr auto kMonospacePaths = "tvfx-monospace-paths"_cs;
inline constexpr auto kSelectedPaths = "tvfx-selected-paths"_cs;
inline constexpr auto kMediaShortcuts = "tvfx-media-shortcuts"_cs;
inline constexpr auto kExternalVideo = "tvfx-external-video"_cs;
inline constexpr auto kTrustedRoot = "tvfx-trusted-root"_cs;

[[nodiscard]] inline bool Enabled(std::string_view key) {
	return Core::App().settings().readPref<bool>(key, true);
}

[[nodiscard]] inline QString TrustedRoot() {
	return QString::fromUtf8(Core::App().settings().readPref<QByteArray>(
		kTrustedRoot,
		"//Server2/Files/Projects/"_q));
}

#ifdef Q_OS_WIN
[[nodiscard]] QString NormalizeTrustedRoot(QString text);
#endif

} // namespace TVfx

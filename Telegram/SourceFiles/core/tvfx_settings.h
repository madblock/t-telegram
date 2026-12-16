/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

#include "core/application.h"
#include "core/core_settings.h"

class DocumentData;

namespace TVfx {

inline constexpr auto kMonospacePaths = "tvfx-monospace-paths"_cs;
inline constexpr auto kSelectedPaths = "tvfx-selected-paths"_cs;
inline constexpr auto kAutomaticPaths = "tvfx-automatic-paths"_cs;
inline constexpr auto kWindowsSeparators = "tvfx-windows-separators"_cs;
inline constexpr auto kOpenPaths = "tvfx-open-paths"_cs;
inline constexpr auto kExternalImage = "tvfx-external-image"_cs;
inline constexpr auto kExternalGif = "tvfx-external-gif"_cs;
inline constexpr auto kExternalVideo = "tvfx-external-video"_cs;
inline constexpr auto kTrustedRoot = "tvfx-trusted-root"_cs;
inline constexpr auto kHighlightPrivate = "tvfx-highlight-private"_cs;
inline constexpr auto kMentionColor = "tvfx-mention-color"_cs;
inline constexpr auto kHighlightMentions = "tvfx-highlight-mentions"_cs;

[[nodiscard]] inline bool Enabled(std::string_view key) {
	return Core::App().settings().readPref<bool>(
		key,
		key != kOpenPaths && key != kExternalImage);
}

[[nodiscard]] std::string_view ViewerPreference(not_null<DocumentData*> document);

[[nodiscard]] inline QString TrustedRoot() {
	return QString::fromUtf8(Core::App().settings().readPref<QByteArray>(
		kTrustedRoot,
		"//Server2/Files/Projects/"_q));
}

#ifdef Q_OS_WIN
inline int PathPresentationRevision = 0;
inline rpl::event_stream<> MentionHighlightChanges;
inline rpl::event_stream<> MentionColorChanges;

[[nodiscard]] inline QColor MentionColor() {
	static const auto red = Window::Theme::DefaultAccentColors(
		Window::Theme::EmbeddedType::Default)[5];
	return QColor::fromRgb(Core::App().settings().readPref<int>(
		kMentionColor,
		red.rgb() & 0xffffff));
}

[[nodiscard]] QString NormalizeTrustedRoot(QString text);
#endif

} // namespace TVfx

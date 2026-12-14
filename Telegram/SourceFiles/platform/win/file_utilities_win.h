/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

#include "platform/platform_file_utilities.h"

struct TextWithEntities;

namespace Platform {
namespace File {

struct StudioPathRange {
	int offset;
	int length;
	bool automatic;
};

enum class StudioPathAction {
	Open,
	Reveal,
};

[[nodiscard]] QString StudioPath(QString text);
[[nodiscard]] std::vector<StudioPathRange> MessageStudioPaths(
	const TextWithEntities &text);
[[nodiscard]] QString DisplayStudioPath(QString original);
[[nodiscard]] QString ForwardStudioPath(QString original);
[[nodiscard]] bool HandleStudioPathClick(
	const QString &normalized,
	Qt::KeyboardModifiers modifiers);
void DispatchStudioPath(const QString &path, StudioPathAction action);

inline QString UrlToLocal(const QUrl &url) {
	return ::File::internal::UrlToLocalDefault(url);
}

namespace Unfused {

inline void UnsafeOpenUrl(const QString &url) {
	return ::File::internal::UnsafeOpenUrlDefault(url);
}

} // namespace Unfused
} // namespace File
} // namespace Platform

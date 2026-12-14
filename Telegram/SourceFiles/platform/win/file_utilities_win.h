/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

#include "platform/platform_file_utilities.h"

namespace Platform {
namespace File {

enum class StudioPathAction {
	Open,
	Reveal,
};

[[nodiscard]] QString StudioPath(QString text);
[[nodiscard]] bool HandleStudioPathClick(QString text, Qt::KeyboardModifiers modifiers);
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

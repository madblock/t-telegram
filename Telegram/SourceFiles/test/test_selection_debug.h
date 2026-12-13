/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

#include "base/basic_types.h"

class HistoryItem;
struct TextForMimeData;

namespace Ui {
class PopupMenu;
} // namespace Ui

namespace Tgw {
class WidgetSelection;
} // namespace Tgw

namespace Test {

#if defined Q_OS_WIN && defined _DEBUG
void AddSelectionDebugInfo(
	not_null<Ui::PopupMenu*> menu,
	const HistoryItem *item,
	const TextForMimeData &selection,
	const QString &input = {},
	const QString *path = nullptr);
void AddWidgetSelectionDebugInfo(
	not_null<Ui::PopupMenu*> menu,
	const Tgw::WidgetSelection &widget);
#else
inline void AddSelectionDebugInfo(
		not_null<Ui::PopupMenu*>,
		const HistoryItem *,
		const TextForMimeData &,
		const QString & = {},
		const QString * = nullptr) {
}
inline void AddWidgetSelectionDebugInfo(
		not_null<Ui::PopupMenu*>,
		const Tgw::WidgetSelection &) {
}
#endif

} // namespace Test

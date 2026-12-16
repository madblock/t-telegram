/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

#include "base/basic_types.h"
#include "ui/click_handler.h"

class HistoryItem;
struct TextForMimeData;

namespace HistoryView {
class Element;
} // namespace HistoryView

namespace Ui {
class ChatStyle;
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
	const QString *path = nullptr,
	const ClickHandlerPtr &link = {},
	const QString &actionPath = {},
	int selectionOffset = -1,
	const HistoryView::Element *view = nullptr,
	const Ui::ChatStyle *style = nullptr);
void AddWidgetSelectionDebugInfo(
	not_null<Ui::PopupMenu*> menu,
	const Tgw::WidgetSelection &widget);
#else
inline void AddSelectionDebugInfo(
		not_null<Ui::PopupMenu*>,
		const HistoryItem *,
		const TextForMimeData &,
		const QString & = {},
		const QString * = nullptr,
		const ClickHandlerPtr & = {},
		const QString & = {},
		int = -1,
		const HistoryView::Element * = nullptr,
		const Ui::ChatStyle * = nullptr) {
}
inline void AddWidgetSelectionDebugInfo(
		not_null<Ui::PopupMenu*>,
		const Tgw::WidgetSelection &) {
}
#endif

} // namespace Test

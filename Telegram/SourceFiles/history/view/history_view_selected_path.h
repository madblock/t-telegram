/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

#include "ui/click_handler.h"

class HistoryItem;
struct TextForMimeData;

namespace Ui {
class ChatStyle;
class PopupMenu;
} // namespace Ui

namespace HistoryView {

class Element;

bool AddStudioPathActions(
	not_null<Ui::PopupMenu*> menu,
	const HistoryItem *item,
	const ClickHandlerPtr &link,
	const TextForMimeData &selection,
	int selectionOffset = -1,
	const Element *view = nullptr,
	const Ui::ChatStyle *style = nullptr);

} // namespace HistoryView

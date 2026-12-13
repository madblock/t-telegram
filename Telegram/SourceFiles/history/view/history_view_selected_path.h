/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

class HistoryItem;
struct TextForMimeData;

namespace Ui {
class PopupMenu;
} // namespace Ui

namespace HistoryView {

void AddSelectedPathActions(
	not_null<Ui::PopupMenu*> menu,
	const HistoryItem *item,
	const TextForMimeData &selection);

} // namespace HistoryView

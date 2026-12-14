/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

class HistoryItem;

namespace HistoryView {

class Element;

void InitElementTextPart(not_null<Element*> view, Ui::Text::String &text);

#ifdef Q_OS_WIN
[[nodiscard]] std::unique_ptr<Ui::Text::String> SetStudioMessageText(
	Ui::Text::String &target,
	const TextWithEntities &source,
	const TextParseOptions &options,
	const Ui::Text::MarkedContext &context,
	HistoryItem *item);
#endif

} // namespace HistoryView

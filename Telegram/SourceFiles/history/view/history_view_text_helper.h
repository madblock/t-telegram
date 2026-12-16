/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

class HistoryItem;

namespace Ui {
struct MessageStyle;
} // namespace Ui

namespace HistoryView {

class Element;

void InitElementTextPart(
	not_null<Element*> view,
	Ui::Text::String &text,
	Fn<void()> spoilerRevealed = nullptr);

#ifdef Q_OS_WIN
struct MentionColors {
	QColor foreground;
	QColor background;
};

[[nodiscard]] MentionColors UsernameMentionColors(const Ui::MessageStyle &st);

[[nodiscard]] bool IsMentionHighlightChat(not_null<const HistoryItem*> item);
[[nodiscard]] bool MatchesUsernameMention(
	const EntityInText &entity,
	QStringView text,
	QStringView username);
[[nodiscard]] EntitiesInText UsernameMentionHighlights(
	const TextWithEntities &source,
	QStringView username);

[[nodiscard]] std::unique_ptr<Ui::Text::String> SetWindowsMessageText(
	Ui::Text::String &target,
	const TextWithEntities &source,
	const TextParseOptions &options,
	const Ui::Text::MarkedContext &context,
	HistoryItem *item,
	const EntitiesInText &mentionHighlights);
#endif

} // namespace HistoryView

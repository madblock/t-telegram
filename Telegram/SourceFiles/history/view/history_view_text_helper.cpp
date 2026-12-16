/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "history/view/history_view_text_helper.h"

#include "base/weak_ptr.h"
#include "core/click_handler_types.h"
#include "data/stickers/data_custom_emoji.h"
#include "data/data_document.h"
#include "data/data_session.h"
#include "history/view/history_view_element.h"
#include "history/view/history_view_reaction_preview.h"
#include "history/history.h"
#include "main/main_session.h"
#include "window/window_session_controller.h"

#ifdef Q_OS_WIN
#include "core/tvfx_settings.h"
#include "data/data_peer.h"
#include "history/history_item.h"
#include "platform/win/file_utilities_win.h"
#include "styles/style_chat.h"
#include "ui/chat/chat_style.h"
#include "ui/color_contrast.h"
#include "ui/text_line_breaks.h"
#include "ui/username_mention.h"
#include <QtCore/QScopedValueRollback>
#endif

namespace HistoryView {

#ifdef Q_OS_WIN
// T-VFX TT-006 Highlight literal mentions of the conversation account.
MentionColors UsernameMentionColors(const Ui::MessageStyle &st) {
	const auto color = TVfx::MentionColor();
	const auto background = anim::color(st.msgBg, color, 0.14);
	auto foreground = anim::color(color, st.historyTextFg, 0.30);
	if (Ui::CountContrast(foreground, background) < 4.5) {
		const auto target = (Ui::CountContrast(Qt::black, background) >= 4.5)
			? QColor(Qt::black)
			: QColor(Qt::white);
		for (auto step = 1; step <= 10; ++step) {
			foreground = anim::color(color, target, step / 10.);
			if (Ui::CountContrast(foreground, background) >= 4.5) {
				break;
			}
		}
	}
	return { foreground, background };
}

bool IsMentionHighlightChat(not_null<const HistoryItem*> item) {
	const auto peer = item->history()->peer;
	return peer->isChat() || peer->isMegagroup();
}

bool MatchesUsernameMention(
		const EntityInText &entity,
		QStringView text,
		QStringView username) {
	return entity.type() == EntityType::Mention
		&& !username.isEmpty()
		&& entity.length() == username.size() + 1
		&& entity.validForText(text.size())
		&& text[entity.offset()] == u'@'
		&& text.mid(entity.offset() + 1, username.size()).compare(
			username, Qt::CaseInsensitive) == 0;
}

EntitiesInText UsernameMentionHighlights(
		const TextWithEntities &source,
		QStringView username) {
	auto result = EntitiesInText();
	auto spoilers = ReplacedTextRanges();
	auto excluded = ReplacedTextRanges();
	for (const auto &entity : source.entities) {
		if (!entity.validForText(source.text.size())) {
			continue;
		}
		const auto end = entity.offset() + entity.length();
		if (entity.type() == EntityType::Spoiler) {
			spoilers.add(entity.offset(), end);
		} else if (entity.type() == EntityType::Code
			|| entity.type() == EntityType::Pre
			|| EntityReplacesText(entity)) {
			excluded.add(entity.offset(), end);
		}
	}
	spoilers.prepare();
	excluded.prepare();
	for (const auto &entity : source.entities) {
		if (!MatchesUsernameMention(entity, source.text, username)) {
			continue;
		}
		const auto from = entity.offset();
		const auto till = from + entity.length();
		if (!excluded.overlaps(from, till)) {
			result.push_back({ EntityType::Semibold, from, entity.length() });
			result.push_back({ EntityType::Colorized, from, entity.length(),
				QString(spoilers.overlaps(from, till) ? 1 : 2,
					QChar(Ui::Text::kUsernameMentionColor)) });
		}
	}
	return result;
}

std::unique_ptr<Ui::Text::String> SetWindowsMessageText(
		Ui::Text::String &target,
		const TextWithEntities &source,
		const TextParseOptions &options,
		const Ui::Text::MarkedContext &context,
		HistoryItem *item,
		const EntitiesInText &mentionHighlights) {
	auto shown = source;
	auto spans = std::vector<Platform::File::StudioPathRange>();
	auto links = std::vector<ClickHandlerPtr>();
	if (item && !item->hideLinks() && !item->forbidsForward()
		&& item->history()->peer->allowsForwarding()) {
		spans = Platform::File::MessageStudioPaths(source);
		for (const auto [offset, length, automatic] : spans) {
			const auto original = source.text.mid(offset, length);
			const auto displayed = Platform::File::DisplayStudioPath(original);
			if (displayed != original) {
				shown.text.replace(offset, length, displayed);
			}
			if (!automatic) {
				continue;
			}
			const auto handler = std::make_shared<MonospaceClickHandler>(
				displayed, EntityType::CustomUrl);
			handler->setProperty(kOriginalStudioPathProperty, original);
			links.push_back(handler);
			shown.entities.push_back({ EntityType::CustomUrl, offset, length,
				u"internal:index"_q + QChar(ushort(links.size())) });
		}
	}
	if (!mentionHighlights.empty()) {
		Ui::Text::UsernameMentionPadding = st::msgTagBadgePadding;
		shown.entities += mentionHighlights;
	}
	if (!source.entities.empty() && (!links.empty() || !mentionHighlights.empty())) {
		std::stable_sort(shown.entities.begin(), shown.entities.end(),
			[](const EntityInText &a, const EntityInText &b) {
				return a.offset() < b.offset();
			});
	}
	const auto parse = [&] {
		target.setMarkedText(st::messageTextStyle, shown, options, context);
	};
	if (spans.empty()) {
		parse();
	} else {
		ranges::sort(
			spans,
			ranges::less{},
			&Platform::File::StudioPathRange::offset);
		auto next = spans.begin();
		auto from = int64();
		auto till = int64();
		const auto check = [&](QStringView text, int index) -> std::optional<bool> {
			while (index >= till) {
				if (next == spans.end()) {
					return std::nullopt;
				}
				std::tie(from, till) = ApplyModificationsFrom(
					next->offset, next->offset + next->length, target);
				++next;
			}
			if (index < from) {
				return std::nullopt;
			}
			const auto separator = [](QChar ch) {
				return ch == u'/' || ch == u'\\';
			};
			return (index == from)
				|| (separator(text[index - 1]) != separator(text[index]));
		};
		const auto hook = Ui::Text::LineBreakOverride{ &target, check };
		const auto guard = QScopedValueRollback(
			Ui::Text::CurrentLineBreakOverride, &hook);
		parse();
	}
	for (auto i = 0; i != int(links.size()); ++i) {
		target.setLink(i + 1, links[i]);
	}
	return (shown.text != source.text || !mentionHighlights.empty())
		? std::make_unique<Ui::Text::String>(
			st::messageTextStyle, source, options, target.minResizeWidth(), context)
		: nullptr;
}
#endif

void InitElementTextPart(
		not_null<Element*> view,
		Ui::Text::String &text,
		Fn<void()> spoilerRevealed) {
	if (view->context() == Context::MediaEditor) {
		text.setSpoilerRevealed(true, anim::type::instant);
	}
	if (text.hasSpoilers()) {
		text.setSpoilerLinkFilter([weak = base::make_weak(view),
				spoilerRevealed = std::move(spoilerRevealed)](
				const ClickContext &context) {
			const auto button = context.button;
			const auto view = weak.get();
			if (button != Qt::LeftButton || !view) {
				return false;
			}
			if (spoilerRevealed) {
				spoilerRevealed();
			}
			view->history()->owner().registerShownSpoiler(view);
			return true;
		});
	}
	if (text.hasCollapsedBlockquots()) {
		const auto weak = base::make_weak(view);
		text.setBlockquoteExpandCallback([=](int quoteIndex, bool expanded) {
			if (const auto view = weak.get()) {
				view->blockquoteExpandChanged();
			}
		});
	}
	if (text.hasCustomEmoji()) {
		text.setCustomEmojiClickHandler(
			[](QStringView entityData) {
				return Data::ParseCustomEmojiData(entityData) != 0;
			},
			[weak = base::make_weak(view)](
					QStringView entityData,
					ClickContext context) {
				const auto view = weak.get();
				if (!view) {
					return;
				}
				const auto my = context.other.value<ClickHandlerContext>();
				if (const auto controller = my.sessionWindow.get()) {
					const auto documentId = Data::ParseCustomEmojiData(entityData);
					if (documentId) {
						ShowReactionPreview(
							controller,
							my.itemId,
							Data::ReactionId{ documentId },
							true);
					}
				}
			});
	}
}

} // namespace HistoryView

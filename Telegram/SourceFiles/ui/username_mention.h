#pragma once

#include "ui/text/text_block.h"

namespace Ui::Text {

inline constexpr auto kUsernameMentionColor = 9;
inline QMargins UsernameMentionPadding;

struct MentionEdges {
	bool left;
	bool right;
};

inline bool IsUsernameMention(const AbstractBlock *block) {
	return block->colorIndex() == kUsernameMentionColor + 1
		&& block->linkIndex() != 0
		&& (block->flags() & TextBlockFlag::Semibold)
		&& (!block->bgIndex() || block->bgIndex() == kUsernameMentionColor);
}

inline MentionEdges UsernameMentionEdges(
		const Blocks &blocks,
		Blocks::const_iterator block,
		int from,
		int till,
		int length) {
	const auto continues = [&](const Block &other) {
		return IsUsernameMention(other.get())
			&& other->linkIndex() == (*block)->linkIndex();
	};
	const auto next = block + 1;
	return {
		.left = (from == (*block)->position())
			&& (block == blocks.begin() || !continues(*(block - 1))),
		.right = (next == blocks.end())
			? (till == length)
			: (till == (*next)->position() && !continues(*next)),
	};
}

} // namespace Ui::Text

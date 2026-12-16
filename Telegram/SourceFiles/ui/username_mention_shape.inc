	if (si.num_glyphs && IsUsernameMention(block)) {
		const auto from = _offset + si.position;
		const auto edges = UsernameMentionEdges(
			_tBlocks,
			blockIt,
			from,
			from + _engine.length(item),
			_t->length());
		const auto glyphs = _engine.shapedGlyphs(&si);
		if (edges.left) {
			const auto padding = UsernameMentionPadding.left();
			glyphs.offsets[0].x += padding;
			glyphs.advances[0] += padding;
			si.width += padding;
		}
		if (edges.right) {
			const auto padding = UsernameMentionPadding.right();
			glyphs.advances[si.num_glyphs - 1] += padding;
			si.width += padding;
		}
	}

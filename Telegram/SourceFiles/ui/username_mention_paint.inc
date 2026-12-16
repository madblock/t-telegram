			if (_background.brush && IsUsernameMention(block)) {
				const auto edges = UsernameMentionEdges(
					_t->_blocks,
					blockIt,
					_localFrom + itemStart,
					_localFrom + itemEnd,
					_t->length());
				const auto &padding = UsernameMentionPadding;
				const auto height = textHeight + padding.top() + padding.bottom();
				const auto radius = height / 2.;
				const auto left = itemRange.from.toInt();
				const auto width = itemRange.till.toInt() - left;
				auto rect = QRectF(left, textTop + (textHeight - height) / 2,
					width, height);
				_p->save();
				if (hasSelected) {
					_p->setClipRegion(
						QRegion(rect.toRect()) - QRegion(selectedRect),
						Qt::IntersectClip);
				} else {
					_p->setClipRect(rect, Qt::IntersectClip);
				}
				rect.adjust(edges.left ? 0. : -radius, 0.,
					edges.right ? 0. : radius, 0.);
				_p->setRenderHint(QPainter::Antialiasing);
				_p->setPen(Qt::NoPen);
				_p->setBrush(*_background.brush);
				_p->drawRoundedRect(rect, radius, radius);
				_p->restore();
				fillSelectRange(fillSelect, textTop, textHeight);
			} else

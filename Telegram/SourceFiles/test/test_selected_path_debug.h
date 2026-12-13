/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

#include "base/basic_types.h"

#ifdef _DEBUG
#include "ui/widgets/popup_menu.h"

#include <QtCore/QJsonDocument>
#include <QtCore/QJsonObject>
#include <QtGui/QClipboard>
#include <QtGui/QGuiApplication>
#include <typeinfo>
#else
namespace Ui {
class PopupMenu;
} // namespace Ui
#endif

namespace Test {

#ifdef _DEBUG
inline void AddRejectedPathAction(
		not_null<Ui::PopupMenu*> menu,
		const QString &selection,
		const QString &input) {
	const auto owner = menu->parentWidget();
	const auto route = owner ? typeid(*owner).name() : "unknown";
	menu->addAction(u"Not a path, copy debug info"_q, [=] {
		const auto report = QJsonObject{
			{ u"diagnostic"_q, u"TT-004 StudioPath rejected the selection"_q },
			{ u"menuOwner"_q, QString::fromUtf8(route) },
			{ u"selection"_q, selection },
			{ u"parserInput"_q, input },
			{ u"inputUtf8Hex"_q, QString::fromLatin1(input.toUtf8().toHex(' ')) },
		};
		QGuiApplication::clipboard()->setText(
			QString::fromUtf8(QJsonDocument(report).toJson()));
	});
}
#else
inline void AddRejectedPathAction(
		not_null<Ui::PopupMenu*>,
		const QString &,
		const QString &) {
}
#endif

} // namespace Test

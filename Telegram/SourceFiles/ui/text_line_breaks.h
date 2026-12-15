#pragma once

#include "ui/text/text.h"

#include <optional>

namespace Ui::Text {

struct LineBreakOverride {
	const String *target;
	Fn<std::optional<bool>(QStringView, int)> check;
};

inline thread_local const LineBreakOverride *CurrentLineBreakOverride = nullptr;

} // namespace Ui::Text

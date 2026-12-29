#include "pch.h"
#include "Assert.h"
#include "ErrorDialog.h"
#include "Core/Log/Log.h"
#include <format>

namespace zero {

void ReportAssertFailure(std::string_view condition, std::string_view message, std::string_view file, int line) {
	// 1. std::format で、上の3行を1つの文字列にする
	const std::string assertMessage = std::format("Condition:{}\nMessage:{}\nFile:{}\nLine:{}"
												  , condition, message, file, line);

	// 2. Log::Error で記録する
	Log::Error("{}", assertMessage);

	// 3. ErrorDialog::Show で表示する
	ErrorDialog::Show(assertMessage);
}
}
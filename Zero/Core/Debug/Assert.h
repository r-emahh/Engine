#pragma once
#include <string_view>

namespace zero {

// Assert の失敗を記録して表示する。ZERO_ASSERT から呼ばれる
void ReportAssertFailure(std::string_view condition, std::string_view message, std::string_view file, int line);

}

// 成り立つはずの前提を確認する。Release では何もしない
#ifdef _DEBUG
#define ZERO_ASSERT(condition, message) \
	do { \
		if (!(condition)) { \
			zero::ReportAssertFailure(#condition, message, __FILE__, __LINE__); \
			__debugbreak(); \
		} \
	} while (false)
#else
#define ZERO_ASSERT(condition, message) ((void)sizeof(!(condition)))
#endif
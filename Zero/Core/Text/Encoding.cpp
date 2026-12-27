#include "pch.h"
#include "Encoding.h"

namespace zero {

// UTF-8 の文字列を、Windows API 用の UTF-16 に変換する
std::wstring zero::ToWide(std::string_view text) {
	const int length = static_cast<int>(text.size());
	const int size = MultiByteToWideChar(CP_UTF8, 0, text.data(), length, nullptr, 0);
	std::wstring result(size, L'\0');
	MultiByteToWideChar(CP_UTF8, 0, text.data(), length, result.data(), size);
	return result;
}

}
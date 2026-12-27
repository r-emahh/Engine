#include "pch.h"
#include "ErrorDialog.h"
#include "Core/Text/Encoding.h"
#include <Windows.h>

namespace zero {

void ErrorDialog::Show(std::string_view message) {
	// 1. UTF-16 に変換して、変数で受ける
	const std::wstring wideLine = ToWide(message);

	// 2. MessageBoxW で表示する
	MessageBoxW(nullptr, wideLine.c_str(), L"Error", MB_OK | MB_ICONERROR);

}

}
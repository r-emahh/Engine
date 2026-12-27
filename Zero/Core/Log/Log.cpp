#include "pch.h"
#include <Windows.h>
#include <format>
#include "Log.h"
#include "Core/Text/Encoding.h"

namespace zero {

namespace {

// 専用コンソールの出力先。開いていなければ nullptr
HANDLE consoleHandle = nullptr;


// ログレベルを表示用の文字列に変換する
std::string_view ToString(zero::LogLevel logLevel) {
	switch (logLevel) {
		case zero::LogLevel::Debug:
			return "Debug";

		case zero::LogLevel::Warning:
			return "Warning";

		case zero::LogLevel::Error:
			return "Error";
	}
	return "Unknown";
}

}

void zero::Log::Initialize(const LogConfig& config) {
	// 使わない設定、または既に開いているなら何もしない
	if (!config.useConsole || consoleHandle != nullptr) {
		return;
	}

	// コンソールを開く。失敗しても「出力」ウィンドウには出せるので続行する
	if (AllocConsole() == FALSE) {
		return;
	}
	consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
}

// 出力関数の実装はcppで行う
void zero::Log::Write(const LogLevel logLevel, const std::string_view logText) {

	// 受け取ったログレベルや文字列を整形する
	const std::string line = std::format("[{}] {}\n", ToString(logLevel), logText);

	// UTF-8 から UTF-16 に変換する
	const std::wstring wideLine = ToWide(line);

	// 専用コンソールに出す設定がオンならそちらに出力する
	if (consoleHandle != nullptr) {
		WriteConsoleW(consoleHandle, wideLine.c_str(), static_cast<DWORD>(wideLine.size()), nullptr, nullptr);
	}

	// 設定がオフならVSの「出力」ウィンドウに出す
	OutputDebugStringW(wideLine.c_str());
}

}
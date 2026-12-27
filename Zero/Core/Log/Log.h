#pragma once
#include "LogConfig.h"
#include <format>
#include <string>
#include <string_view>
#include <utility>

namespace zero {

// ログ出力クラス。DxLibに依存しない
class Log {

public:

	template <class... Args>
	static void Debug(std::format_string<Args...> logText, Args&&... args) {

		// 文字列を組み立てる
		const std::string message = std::format(logText, std::forward<Args>(args)...);

		// ログレベル（Debug）をつけて出力する
		Write(LogLevel::Debug, message);
	}

	template <class... Args>
	static void Warning(std::format_string<Args...> logText, Args&&... args) {
		// 文字列を組み立てる
		const std::string message = std::format(logText, std::forward<Args>(args)...);

		// ログレベル（Warning）をつけて出力する
		Write(LogLevel::Warning, message);
	}

	template <class... Args>
	static void Error(std::format_string<Args...> logText, Args&&... args) {
		// 文字列を組み立てる
		const std::string message = std::format(logText, std::forward<Args>(args)...);

		// ログレベル（Error）をつけて出力する
		Write(LogLevel::Error, message);
	}


private:

	friend class Application;
	// Initialize を呼べるのは Application だけにする
	// 出力先を準備する。アプリの起動時に1回呼ぶ
	static void Initialize(const LogConfig& config);

	// ログを出力する関数
	static void Write(const LogLevel logLevel, const std::string_view logText);

};


}
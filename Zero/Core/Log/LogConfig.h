#pragma once

namespace zero {

// Logの重要度、下に行くほど重い
enum class LogLevel {
	Debug,
	Warning,
	Error
};

// ログ出力の設定を格納する構造体
struct LogConfig {
	// 専用コンソールを開くかどうか。初期値はfalse
	bool useConsole = false;
};

}
#pragma once
#include "Core/DxLib/DxLibConfig.h"
#include "Core/Log/LogConfig.h"
#include "Core/Time/TimeConfig.h"

namespace zero {

/// <summary>
/// アプリケーション全体の設定を格納する構造体
/// </summary>
struct AppConfig {

	// DxLibのコンフィグ構造体
	DxLibConfig dxLibConfig;

	// Timeのコンフィグ構造体
	TimeConfig timeConfig;

	// Logのコンフィグ構造体
	LogConfig logConfig;
};

}

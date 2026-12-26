#pragma once
#include "Core/DxLib/DxLibConfig.h"
#include "Core/Time/TimeConfig.h"

namespace zero {

/// <summary>
/// アプリケーション全体の設定を格納する構造体
/// </summary>
struct AppConfig {

	DxLibConfig dxLibConfig;
	TimeConfig timeConfig;

};

}

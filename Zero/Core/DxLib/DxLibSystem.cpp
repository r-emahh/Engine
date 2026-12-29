#include "pch.h"
#include "DxLibSystem.h"
#include "Core/DxLib/DxLibConfig.h"

namespace zero {

namespace {
// DxLib のログ(Log.txt)は開発中(Debug ビルド)だけ出力する
#ifdef _DEBUG
constexpr int outputDxLibLog = 1;
#else
constexpr int outputDxLibLog = 0;
#endif
}

DxLibSystem::DxLibSystem(const DxLibConfig& config) {

	if (wasInitAttempted) {
		throw std::logic_error("DxLib can be initialized only once per process");
	}

	// ログ出力設定は先に行う
	SetOutApplicationLogValidFlag(outputDxLibLog);

	// 以降、DxLib に渡す文字列はすべて UTF-8 として扱う
	if (SetUseCharCodeFormat(DX_CHARCODEFORMAT_UTF8) == -1) {
		throw std::runtime_error("SetUseCharCodeFormat failed");
	}

	if (ChangeWindowMode(config.isWindowed) != DX_CHANGESCREEN_OK) {
		throw std::runtime_error("ChangeWindowMode failed");
	}

	if (SetGraphMode(config.width, config.height, config.color) != DX_CHANGESCREEN_OK) {
		throw std::runtime_error("SetGraphMode failed");
	}

	if (SetMainWindowText(config.title.c_str()) == -1) {
		throw std::runtime_error("SetMainWindowText failed");
	}

	// フレームの待機は Time 側で行うため、既定では ScreenFlip で垂直同期を待たない
	if (SetWaitVSyncFlag(config.waitVSync ? TRUE : FALSE) == -1) {
		throw std::runtime_error("SetWaitVSyncFlag failed");
	}

	// 失敗した場合、再試行させないように呼び出す前にフラグを立てる。
	wasInitAttempted = true;

	if (DxLib_Init() == -1) {
		throw std::runtime_error("DxLib_Init failed");
	}

	if (SetDrawScreen(DX_SCREEN_BACK) == -1) {
		// コンストラクタで例外を投げるとデストラクタは呼ばれないため、先に DxLib_End を呼ぶ。
		DxLib_End();
		throw std::runtime_error("SetDrawScreen failed");
	}
}

DxLibSystem::~DxLibSystem() {
	DxLib_End();
}

}

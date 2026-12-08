#include "pch.h"
#include "Window.h"
#include "WindowConfig.h"

Window::Window(const WindowConfig& config) {

	if (isCreated) {
		throw std::logic_error("Window already created");
	}

	// ログ出力設定は先に行う
	SetOutApplicationLogValidFlag(FALSE);

	if (ChangeWindowMode(config.isWindowed) != DX_CHANGESCREEN_OK) {
		throw std::runtime_error("ChangeWindowMode failed");
	}

	if (SetGraphMode(config.width, config.height, config.color) != DX_CHANGESCREEN_OK) {
		throw std::runtime_error("SetGraphMode failed");
	}

	if (SetMainWindowText(config.title.c_str()) == -1) {
		throw std::runtime_error("SetMainWindowText failed");
	}

	if (DxLib_Init() == -1) {
		throw std::runtime_error("DxLib_Init failed");
	}

	if (SetDrawScreen(DX_SCREEN_BACK) == -1) {
		// コンストラクタで例外を投げるとデストラクタは呼ばれないため、先に DxLib_End を呼ぶ。
		DxLib_End();
		throw std::runtime_error("SetDrawScreen failed");
	}

	isCreated = true;

}

Window::~Window() {
	DxLib_End();
	isCreated = false;
}

bool Window::ProcessEvents() {
	return ProcessMessage() == 0;
}
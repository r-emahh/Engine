#include "pch.h"
#include "Application.h"
#include "Core/Window/Window.h"
#include "Core/DxLib/WindowConfig.h"
#include "Core/DxLib/DxLibSystem.h"

/// <summary>
/// コンストラクタ
/// </summary>
/// <param name="windowConfig">DxLibの初期生成時に使用する情報をまとめた構造体</param>
Application::Application(const WindowConfig& windowConfig)
	: dxLib(std::make_unique<DxLibSystem>(windowConfig))
	, window(std::make_unique<Window>()) {

}

Application::~Application() = default;


/// <summary>
/// メインループ
/// </summary>
void Application::Run() {
	while (window->ProcessEvents()) {
		Update();

		ClearDrawScreen();
		Draw();
		ScreenFlip();
	}
}

/// <summary>
/// 更新処理
/// </summary>
void Application::Update() {

}

/// <summary>
/// 描画処理
/// </summary>
void Application::Draw() {
	DrawString(0, 0, "Zero", GetColor(255, 255, 255));
}
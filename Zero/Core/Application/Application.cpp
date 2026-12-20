#include "pch.h"
#include "Application.h"
#include "AppConfig.h"
#include "Core/DxLib/DxLibSystem.h"
#include "Core/Window/Window.h"
#include "Core/Time/Time.h"
#include "Core/Scene/Scene.h"
#include <memory>
#include <utility>
#include <stdexcept>

/// <summary>
/// コンストラクタ
/// </summary>
/// <param name="config">アプリケーション全体の設定を格納する構造体</param>
/// <param name="initialScene">最初に呼ばれるシーン</param>
Application::Application(const AppConfig& config, std::unique_ptr<Scene> initialScene)
	: dxLib(std::make_unique<DxLibSystem>(config.dxLibConfig))
	, window(std::make_unique<Window>())
	, time(std::make_unique<Time>(config.timeConfig.targetFps))
	, scene(std::move(initialScene)) {

	// initialSceneがなかった場合、例外を投げる。
	if (!scene) {
		throw std::invalid_argument("initialScene is null");
	}

	// sceneの初期化をする。
	scene->Initialize();

}

/// <summary>
/// デストラクタ
/// </summary>
Application::~Application() {
	scene->Terminate();
}


/// <summary>
/// メインループ
/// </summary>
void Application::Run() {
	time->Reset();
	while (window->ProcessEvents()) {
		time->Tick();
		Update();

		ClearDrawScreen();
		Draw();
		ScreenFlip();

		time->WaitForNextFrame();
	}
}

/// <summary>
/// 更新処理
/// </summary>
void Application::Update() {
	scene->Update(time->DeltaTime());
}

/// <summary>
/// 描画処理
/// </summary>
void Application::Draw() {
	scene->Draw();
}
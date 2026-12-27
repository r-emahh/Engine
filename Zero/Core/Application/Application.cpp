#include "pch.h"
#include "Application.h"
#include "AppConfig.h"
#include "Core/DxLib/DxLibSystem.h"
#include "Core/Window/Window.h"
#include "Core/Time/Time.h"
#include "Core/Scene/Scene.h"
#include "Core/Log/Log.h"
#include <memory>
#include <stdexcept>
#include <utility>

namespace zero {

/// <summary>
/// コンストラクタ
/// </summary>
/// <param name="config">アプリケーション全体の設定を格納する構造体</param>
Application::Application(const AppConfig& config) {

	// Logの初期化
	Log::Initialize(config.logConfig);

	// DxLibの初期化
	Log::Debug("DxLib の初期化を開始");
	dxLib = std::make_unique<DxLibSystem>(config.dxLibConfig);
	Log::Debug("DxLib の初期化が完了");

	// Windowの初期化
	window = std::make_unique<Window>();

	// Timeの初期化
	time = std::make_unique<Time>(config.timeConfig.targetFps);
}

/// <summary>
/// デストラクタ
/// </summary>
Application::~Application() {

	// Run() の前や、シーンの初期化に失敗したときは空になる
	if (scene) {
		scene->Terminate();
	}
}


/// <summary>
/// メインループ
/// </summary>
void Application::Run(std::unique_ptr<Scene> initialScene) {
	if (!initialScene) {
		throw std::invalid_argument("initialScene is null");
	}

	// 初期化に成功したシーンだけを保持する（失敗時に Terminate() を呼ばないため）
	initialScene->Initialize();
	scene = std::move(initialScene);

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

}

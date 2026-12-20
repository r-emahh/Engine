#include "pch.h"
#include "Application.h"
#include "Core/DxLib/DxLibConfig.h"
#include "Core/DxLib/DxLibSystem.h"
#include "Core/Window/Window.h"
#include "Core/Scene/Scene.h"
#include <memory>
#include <utility>
#include <stdexcept>

/// <summary>
/// コンストラクタ
/// </summary>
/// <param name="config">DxLibの初期生成時に使用する情報をまとめた構造体</param>
/// <param name="initialScene">最初に呼ばれるシーン</param>
Application::Application(const DxLibConfig& config, std::unique_ptr<Scene> initialScene)
	: dxLib(std::make_unique<DxLibSystem>(config))
	, window(std::make_unique<Window>())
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
	scene->Update();
}

/// <summary>
/// 描画処理
/// </summary>
void Application::Draw() {
	scene->Draw();
}
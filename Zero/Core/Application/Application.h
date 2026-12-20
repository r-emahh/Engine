#pragma once
#include <memory>

struct DxLibConfig;
class DxLibSystem;
class Window;

/// <summary>
/// アプリケーション全体の寿命とメインループを管理するクラス
/// </summary>
class Application {
public:
	explicit Application(const DxLibConfig& config);
	~Application();

	// コピー、ムーブ禁止
	Application(const Application&) = delete;
	Application& operator=(const Application&) = delete;

	void Run();

private:

	// TODO : Update()、Draw()は将来SceneManagerの呼び出し先にする

	void Update();
	void Draw();

	// 生成順と破棄順を意識してメンバ変数を宣言する
	std::unique_ptr<DxLibSystem> dxLib;
	std::unique_ptr<Window> window;
};
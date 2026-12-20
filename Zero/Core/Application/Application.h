#pragma once
#include <memory>

struct AppConfig;
class DxLibSystem;
class Window;
class Time;
class Scene;

/// <summary>
/// アプリケーション全体の寿命とメインループを管理するクラス
/// </summary>
class Application {
public:
	Application(const AppConfig& config, std::unique_ptr<Scene> initialScene);
	~Application();

	// コピー、ムーブ禁止
	Application(const Application&) = delete;
	Application& operator=(const Application&) = delete;

	void Run();

private:

	// TODO : Update()、Draw()は将来SceneManagerの呼び出し先にする

	void Update();
	void Draw();

	/// <summary>
	/// 生成順と破棄順を意識してメンバ変数を宣言する。
	/// メンバは逆順に破棄されるため、
	/// scene → time → window → dxLib 
	/// の順番に破棄される
	/// </summary>
	std::unique_ptr<DxLibSystem> dxLib;
	std::unique_ptr<Window> window;
	std::unique_ptr<Time> time;
	std::unique_ptr<Scene> scene;
};
#pragma once
#include <memory>

struct WindowConfig;
class Window;

/// <summary>
/// アプリケーション全体の寿命とメインループを管理するクラス
/// </summary>
class Application {
public:
	explicit Application(const WindowConfig& windowConfig);
	~Application();
	Application(const Application&) = delete;
	Application& operator=(const Application&) = delete;

	void Run();

private:
	// TODO : Update()、Draw()は将来SceneManagerの呼び出し先にする

	void Update();
	void Draw();

	std::unique_ptr<Window> window;

};
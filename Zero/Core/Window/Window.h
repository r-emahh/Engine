#pragma once

namespace zero {

/// <summary>
/// メッセージ処理・ウィンドウ状態の操作
/// </summary>
class Window {
public:
	Window() = default;
	~Window() = default;

	bool ProcessEvents();
};

}

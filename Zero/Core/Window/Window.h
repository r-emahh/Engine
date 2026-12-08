#pragma once
#include "pch.h"
struct WindowConfig;

/// <summary>
/// DXライブラリのウィンドウ生成・初期化をするクラス
/// </summary>
class Window {
public:
	explicit Window(const WindowConfig& config);
	~Window();

	// DxLib_Endの二重呼び出しを防ぐためにコピーを禁止
	Window(const Window&) = delete;
	Window& operator=(const Window&) = delete;

	bool ProcessEvents();

private:
	static inline bool isCreated = false;

};
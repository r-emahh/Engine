#pragma once
#include <string>

/// <summary>
/// ウィンドウの初期生成時に使用する情報をまとめた構造体
/// </summary>
struct WindowConfig {
	std::string title = "Engine";
	int width = 1280, height = 720;
	int color = 32;
	bool isWindowed = true;
};
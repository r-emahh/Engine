#pragma once
#include <string>

namespace zero {

/// <summary>
/// DxLibの初期生成時に使用する情報をまとめた構造体
/// </summary>
struct DxLibConfig {

	/// <summary>
	/// ウィンドウの名前。
	/// 初期値は"Title"
	/// </summary>
	std::string title = "Title";

	/// <summary>
	/// ウィンドウサイズの値。
	/// 初期値は width = 1280; height = 720;
	/// </summary>
	int width = 1280, height = 720;

	/// <summary>
	/// カラービット
	/// 初期値は32
	/// </summary>
	int color = 32;

	/// <summary>
	/// ウィンドウモードで起動するか。
	/// 初期値はtrue
	/// </summary>
	bool isWindowed = true;

	/// <summary>
	/// VSyncを使用するか否か。
	/// 初期値はfalse
	/// </summary>
	bool waitVSync = false;
};

}

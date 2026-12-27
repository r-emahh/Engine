#include <DxLib.h>
#include <exception>
#include <memory>
#include <string>
#include "Core/Application/AppConfig.h"
#include "Core/Application/Application.h"
#include "Game/Scenes/TitleScene.h"

#include "Core/Log/Log.h"
#include "Core/Text/Encoding.h"

namespace {
// 専用コンソールは開発中(Debug ビルド)だけ開く
#ifdef _DEBUG
bool useConsole = true;
#else
bool useConsole = false;
#endif
}

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {

	zero::AppConfig config{
		.dxLibConfig = {
			.title = "Engine",
			.width = 1280,
			.height = 720,
			.color = 32,
			.isWindowed = true,
			.waitVSync = false },
		.timeConfig = {
			.targetFps = 60 },
		.logConfig{
			.useConsole = useConsole }
	};

	try {
		zero::Application app(config);
		app.Run(std::make_unique<TitleScene>());
	}

	catch (const std::exception& exception) {
		MessageBoxW(nullptr, zero::ToWide(exception.what()).c_str(), L"Error", MB_OK | MB_ICONERROR);
		return -1;
	}

	return 0;
}

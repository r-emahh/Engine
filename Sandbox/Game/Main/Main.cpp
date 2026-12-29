#include <DxLib.h>
#include <exception>
#include <memory>
#include "Core/Application/AppConfig.h"
#include "Core/Application/Application.h"
#include "Game/Scenes/TitleScene.h"
#include "Core/Debug/ErrorDialog.h"

namespace {
// 専用コンソールは開発中(Debug ビルド)だけ開く
#ifdef _DEBUG
constexpr bool useConsole = true;
#else
constexpr bool useConsole = false;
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
		zero::ErrorDialog::Show(exception.what());
		return -1;
	}

	return 0;
}

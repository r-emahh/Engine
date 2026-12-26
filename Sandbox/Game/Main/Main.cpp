#include <DxLib.h>
#include <exception>
#include <memory>
#include "Core/Application/AppConfig.h"
#include "Core/Application/Application.h"
#include "Game/Scene/TitleScene.h"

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
			.targetFps = 60
		}
	};

	try {
		zero::Application app(config);
		app.Run(std::make_unique<TitleScene>());
	}

	catch (const std::exception& exception) {
		MessageBoxA(nullptr, exception.what(), "Error", MB_OK | MB_ICONERROR);
		return -1;
	}

	return 0;
}

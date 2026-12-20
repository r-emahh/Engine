#include <DxLib.h>
#include <exception>
#include "Core/DxLib/DxLibConfig.h"
#include "Core/Application/Application.h"

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
	DxLibConfig config{
		.title = "Engine",
		.width = 1280,
		.height = 720,
		.isWindowed = true
	};

	try {
		Application app(config);
		app.Run();
	}

	catch (const std::exception& exception) {
		MessageBoxA(nullptr, exception.what(), "Error", MB_OK | MB_ICONERROR);
		return -1;
	}

	return 0;
}

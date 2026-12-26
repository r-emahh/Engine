#include <DxLib.h>
#include <exception>
#include <memory>
#include <string>
#include <string_view>
#include "Core/Application/AppConfig.h"
#include "Core/Application/Application.h"
#include "Game/Scene/TitleScene.h"

namespace {
	// UTF-8 の文字列を、Windows API 用の UTF-16 に変換する
	std::wstring ToWide(std::string_view text) {
		const int length = static_cast<int>(text.size());
		const int size = MultiByteToWideChar(CP_UTF8, 0, text.data(), length, nullptr, 0);
		std::wstring result(size, L'\0');
		MultiByteToWideChar(CP_UTF8, 0, text.data(), length, result.data(), size);
		return result;
	}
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
			.targetFps = 60
		}
	};

	try {
		zero::Application app(config);
		app.Run(std::make_unique<TitleScene>());
	}

	catch (const std::exception& exception) {
		MessageBoxW(nullptr, ToWide(exception.what()).c_str(), L"Error", MB_OK | MB_ICONERROR);
		return -1;
	}

	return 0;
}

#include "pch.h"
#include "Time.h"
#include <thread>

#pragma comment(lib, "winmm.lib")

namespace zero {

namespace {
	// ブレークポイントやウィンドウのドラッグで長く止まった後に、deltaTime が巨大にならないための上限
	constexpr float MaxDeltaTime = 0.25f;
	// スリープの誤差を見込み、残り時間がこれ以下になったらビジーウェイトに切り替える
	constexpr auto SpinThreshold = std::chrono::milliseconds(2);
}

Time::Time(int targetFps) {
	if (targetFps <= 0) {
		throw std::invalid_argument("targetFps must be positive");
	}
	frameDuration = std::chrono::duration_cast<Clock::duration>(
		std::chrono::duration<double>(1.0 / targetFps));

	// Windows のスリープ精度を 1ms に上げる(既定は約 15.6ms)
	timeBeginPeriod(1);
	Reset();
}

Time::~Time() {
	timeEndPeriod(1);
}

void Time::Reset() {
	lastTick = Clock::now();
	nextFrame = lastTick + frameDuration;
	deltaTime = 0.0f;
}

void Time::Tick() {
	const auto now = Clock::now();
	deltaTime = std::min(std::chrono::duration<float>(now - lastTick).count(), MaxDeltaTime);
	lastTick = now;
}

void Time::WaitForNextFrame() {
	if (nextFrame - Clock::now() > SpinThreshold) {
		std::this_thread::sleep_until(nextFrame - SpinThreshold);
	}
	while (Clock::now() < nextFrame) {
		// 残りわずかな時間はビジーウェイトで合わせる
	}

	nextFrame += frameDuration;

	// 処理落ちで大きく遅れたときは、遅れを取り戻そうとせず基準を今に合わせ直す
	const auto now = Clock::now();
	if (now > nextFrame) {
		nextFrame = now + frameDuration;
	}
}

}

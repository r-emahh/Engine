#pragma once
#include <chrono>

namespace zero {

/// <summary>
/// デルタタイムの計測と、固定フレームレートの待機を行うクラス
/// </summary>
class Time {
public:
	explicit Time(int targetFps);
	~Time();

	// タイマー精度の設定を二重に戻さないため、コピー禁止
	Time(const Time&) = delete;
	Time& operator=(const Time&) = delete;

	// メインループ開始の直前に呼ぶ
	void Reset();
	// フレームの先頭で呼ぶ
	void Tick();
	// フレームの末尾で呼ぶ
	void WaitForNextFrame();

	float DeltaTime() const { return deltaTime; }

private:
	using Clock = std::chrono::steady_clock;

	Clock::duration frameDuration;
	Clock::time_point lastTick;
	Clock::time_point nextFrame;
	float deltaTime = 0.0f;
};

}

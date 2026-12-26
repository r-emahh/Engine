#include "DxLib.h"
#include "TitleScene.h"

void TitleScene::Update(float deltaTime) {
	fps = (deltaTime > 0.0f) ? 1.0f / deltaTime : 0.0f;
}

void TitleScene::Draw() {
	// テストコード
	DrawString(0, 0, "Zero", GetColor(255, 255, 255));
	DrawFormatString(0, 20, GetColor(255, 255, 255), "FPS: %.1f", fps);
}

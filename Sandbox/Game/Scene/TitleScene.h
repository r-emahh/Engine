#pragma once
#include "Core/Scene/Scene.h"

/// <summary>
/// タイトルシーン（動作確認用）
/// </summary>
class TitleScene :
	public zero::Scene {

public:
	void Update(float deltaTime) override;
	void Draw() override;
private:
	float fps = 0.0f;
};
#pragma once
#include <DxLib.h>
#include "Core/Scene/Scene.h"

/// <summary>
/// タイトルシーン（動作確認用）
/// </summary>
class TitleScene :
	public Scene {

public:
	void Update() override;

	void Draw() override;
};
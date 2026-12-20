#pragma once

/// <summary>
/// Sceneの基底クラス
/// </summary>
class Scene {
public:

	/// <summary>
	/// 仮想デストラクタ
	/// </summary>
	virtual ~Scene() = default;

	/// <summary>
	/// DxLib初期化後に呼ばれる。
	/// リソースの読み取りはコンストラクタではなくInitialize()で行う。
	/// </summary>
	virtual void Initialize() {}
	virtual void Update(float deltaTime) = 0;
	virtual void Draw() = 0;

	/// <summary>
	/// DxLib終了時に呼ばれる
	/// </summary>
	virtual void Terminate() {}

};
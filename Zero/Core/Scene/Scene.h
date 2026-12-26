#pragma once

namespace zero {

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
	/// シーンの生成直後（DxLib初期化後）に呼ばれる。
	/// 継承先のコンストラクタも DxLib 初期化後に実行される。
	/// </summary>
	virtual void Initialize() {}

	virtual void Update(float deltaTime) = 0;

	virtual void Draw() = 0;

	/// <summary>
	/// DxLib終了時に呼ばれる
	/// </summary>
	virtual void Terminate() noexcept {}

};

}

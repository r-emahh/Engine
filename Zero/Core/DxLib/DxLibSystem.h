#pragma once

namespace zero {

struct DxLibConfig;

/// <summary>
/// DxLib の初期化・終了(寿命)を管理するクラス
/// </summary>
class DxLibSystem {
public:
	explicit DxLibSystem(const DxLibConfig& config);
	~DxLibSystem();

	// DxLib_End の二重呼び出しを防ぐためコピー禁止
	DxLibSystem(const DxLibSystem&) = delete;
	DxLibSystem& operator=(const DxLibSystem&) = delete;

private:
	// DxLib はプロセス内で一度だけ初期化する
	static inline bool isInitialized = false;
};

}

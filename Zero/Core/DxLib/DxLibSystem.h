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
	// DxLib の初期化はプロセス内で1回限りとする。
	// 終了後や初期化に失敗した後も再初期化は認めないため、false には戻さない
	static inline bool wasInitAttempted = false;

};

}
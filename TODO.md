# Zero 設計レビュー TODO

2026-12-14 時点のアーキテクチャレビュー（`claude-code-advisor` による）に基づくタスク一覧。

---

## P0: すぐに対応（ビルド整合性・プロジェクト構成）

- [x] **未コミット変更の整理・コミット**
  - コミット `b836479`（`WindowConfig` の名前変更）に追従した以下の未コミットファイルをコミットし、HEAD 単体でビルドできる状態に戻す。
    - `Zero/Core/DxLib/DxLibSystem.cpp`
    - `Zero/Zero.vcxproj`
    - `Zero/Zero.vcxproj.filters`
- [x] **`.agents/` の Git 管理方針を決定**
  - `.gitignore` に追加するか、チーム共有スキルとしてリポジトリにコミットするかを決める。

## P1: 優先度高（モジュール拡張前の基盤分離）

- [x] **フレームワーク（lib）とアプリ（exe）の分離**
  - `Zero`（静的ライブラリ: `Core/` 以下）と `Sandbox`（実行ファイル: `Main.cpp` およびゲームコード）にプロジェクトを分割する。
  - `Zero/Core/Application/Application.cpp` にある仮描画（`DrawString(0, 0, "Zero", ...)`）を取り除き、ゲーム側から初期シーンや設定を差し込めるようにする。
- [x] **設定構造体（`DxLibConfig`）の整理**
  - `AppConfig`（`WindowConfig`, `TimeConfig`, `LogConfig` 等を内包）に整理し、`DxLibSystem` には初期化前に必要な設定のみを渡す。
    - `AppConfig`（`DxLibConfig` + `TimeConfig`）で対応済み。`DxLibConfig` は初期化前の設定のみのため名前を維持。`LogConfig` は Log 実装時に追加する。
  - `Window` 側に初期化後の状態取得・変更責務を寄せる（将来のモード切替・解像度変更とリソース再生成連携を見据える）。
    - 使う機能がまだないため後回し。Window・Display（モード切替・解像度変更）の実装時に対応する。
- [x] **メインループの骨組み・時間制御の導入**
  - `Application::Run()` を `ScreenFlip` の垂直同期待ち依存から脱却させ、デルタタイム計測・固定フレーム待機を組み込む。
    - `Time` クラスと `waitVSync` 設定で対応済み。
  - `ClearDrawScreen()` / `ScreenFlip()` の呼び出しを `Renderer` へ移す準備を行う。
    - P2 の Virtual Screen / Renderer 実装時にまとめて対応する。

## P2: 優先度中（Core モジュールの実装順序）

1. [ ] **Log / Assert**（他モジュールすべての基盤）
2. [ ] **Time**（デルタタイム・FPS 制御）
   - デルタタイム計測と固定 FPS 待機は P1 で実装済み。残りはタイムスケール、可変 FPS など。
3. [ ] **Handle Wrapper（RAII）**（Resource Cache・Font・Audio の前提）
4. [ ] **Input**
5. [ ] **Scene Manager**
6. [ ] **Virtual Screen / Renderer**（レターボックス転送含む）
   - `Application::Run()` にある `ClearDrawScreen()` / `ScreenFlip()` を `Renderer` へ移す。
7. [ ] **Resource Cache**
8. [ ] **Audio**
9. [ ] **Tween 等**

## P3: 細部・ドキュメント整備

- [ ] **`DxLibSystem::isInitialized` の仕様明確化**
  - `~DxLibSystem()` で `false` に戻さない設計（「プロセス内 1 回限り」）を意図している場合、コメントまたはアサートで意図を明記する（再初期化を許す場合はリセットする）。
- [ ] **`Window` の `DxLibSystem` 依存の明示**
  - `Window` コンストラクタで `DxLibSystem&` を受け取るなど、生成順序の前提をコード上で表現する。
- [ ] **環境構築・文字コード方針の明文化**
  - `$(DxLibDir)` 環境変数の設定手順を `README` 等に記載する。
  - 文字コード方針（現状の MultiByte / CP932 維持か `/utf-8` 移行か）を Font / Log 実装前に決定する。

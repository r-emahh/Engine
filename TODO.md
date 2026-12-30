# Zero 設計レビュー TODO

2026-12-14 時点のアーキテクチャレビュー（`claude-code-advisor` による）に基づくタスク一覧。
2026-12-25 に、未完了だった P2・P3 を v1.0 までのロードマップ（M0〜M7）へ組み替えた。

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
    - 使う機能がまだないため後回し。Window・Display（モード切替・解像度変更）の実装時（M6）に対応する。
- [x] **メインループの骨組み・時間制御の導入**
  - `Application::Run()` を `ScreenFlip` の垂直同期待ち依存から脱却させ、デルタタイム計測・固定フレーム待機を組み込む。
    - `Time` クラスと `waitVSync` 設定で対応済み。
  - `ClearDrawScreen()` / `ScreenFlip()` の呼び出しを `Renderer` へ移す準備を行う。
    - M1 の Renderer（最小版）実装時に対応する。

## ロードマップ（v1.0 まで）

小さなゲーム（題材の候補: 見下ろし型シューター）を 1 本完成させながら、必要になった順に機能を `Zero` へ入れる。旧 P2・P3 の項目は以下の M0〜M7 に振り分けた。

### 完成の定義

- [ ] タイトル→プレイ→ポーズ→結果→タイトルを 10 周しても落ちず、ハンドルも漏れない。
- [ ] ゲーム側に DxLib の直接呼び出しがない。
- [ ] Release フォルダーを別 PC へ移しても動く。
- [ ] 2 本目の小さなゲームを、既存 API を壊さずに作れる（API の追加は可）。

### 設計方針

- **1 フレームの順序**: Time → Input → シーン切替の反映 → Update → Draw。
- **時間**: 1 フレーム 1 更新。dt は `1 / targetFps × timeScale` に固定する（処理落ち時はスローになる）。UI・フェード用に、倍率をかけない dt も用意する。
- **VSync**: 速度の基準は常に `Time` とする。固定 dt で VSync だけに待たせると、リフレッシュレートによって速度が変わる。
- **Scene への受け渡し**: 参照の束 `GameContext` を引数で渡す。シングルトンは使わない。
- **宣言順**: dxLib → window → time → input → renderer → resources → audio → scenes。破棄は逆順になり、ハンドルが `DxLib_End` より先に解放される。
- **素材の寿命**: シーンが `shared_ptr`、キャッシュが `weak_ptr` で持つ。シーンの破棄がそのまま一括解放になる。static なハンドルは禁止。
- **失敗の扱い**: 起動・読み込みの失敗は例外、呼び出し側のバグは Assert、毎フレームの描画・再生の失敗はログのみ。
- **命名**: `DrawText`、`PlaySound`、`LoadImage`、`CreateFont` は Windows のマクロと衝突するため、関数名に使わない。

### M0: 土台を直す

- [x] **未コミット変更のビルドエラー修正**（C2259）
  - `Scene::Initialize()` を既定の空実装 `{}` に戻す。
- [x] **文字コードを UTF-8 に統一**
  - `Props/Common.props` に `/utf-8` を追加し、`$(DxLibDir)` を外部インクルード扱い（`/external:I` + `/external:W0`）にする。`/utf-8` だけでは DxLib のヘッダーが C4828 でエラーになる。
  - `DxLibSystem` のログ設定の直後で `SetUseCharCodeFormat(DX_CHARCODEFORMAT_UTF8)` を呼ぶ。
  - `MessageBoxA` を UTF-16 変換 + `MessageBoxW` に置き換える。
- [x] **`namespace zero` の導入**
- [x] **Log / Assert**
  - `AppConfig` に `LogConfig` を追加する。DxLib の初期化前・終了後にも書けるよう、DxLib に依存させない。
  - DxLib 自身のログを Debug では有効にする。
- [x] **`DxLibSystem::isInitialized` の仕様明確化**
  - 「プロセス内 1 回限り」とし、意図をコメントに書く。
- [x] **環境構築の整備**
  - `README` に `$(DxLibDir)` の設定手順と DxLib のバージョン（3.25a）を記載する。
  - 日本語コメントが壊れている `DxLib.h` と `DxFunctionWin.h` を配布 zip から入れ直す。
  - x64 の Debug / Release をビルドするローカルスクリプトを用意する。CI は現在何もビルドしていない。

**完了条件**: 日本語のタイトルと文字が化けない。x64 の Debug / Release が警告 0。起動失敗の理由がログとダイアログに残る。

### M1: 操作できる

- [x] **実験（最初に行い、結果を記録する）**
  - 全画面切替で、`SetChangeScreenModeGraphicsSystemResetFlag(FALSE)` により画像・フォントが残るか。
    - 結果: 残る（標準の TRUE では消える）。再読み込みは不要。
  - 16:9 以外の画面で、DxLib 標準の拡大機能により縦横比が保たれ黒帯が出るか。足りなければ `MakeScreen` で自作する。
    - 結果: 保たれる。2560×1600 で上下に約 80px の帯が出た。自作は不要。
  - Alt+Tab の中断・復帰を検知できるか。手持ちのパッドが XInput 対応か。
    - 結果: `SetAlwaysRunFlag(TRUE)` と `GetWindowActiveFlag()` で両方検知できる。パッドは XInput 対応（種類 2）。
- [ ] **Scene の新しい形**
  - `Initialize(GameContext&)` / `Update(GameContext&, float)` / `Draw(Renderer&)` / `Terminate() noexcept`。`Terminate()` は `Initialize()` が成功したときだけ呼ぶ。
- [ ] **Time**
  - 固定 dt、タイムスケール、倍率をかけない dt、実測 FPS（表示用）。
- [ ] **Input**
  - キーボード、マウス、XInput パッド 1 台。Press / Trigger / Release / Hold、アクション割当、デッドゾーン。
- [ ] **Vector2**
- [ ] **Renderer（最小版）**
  - `Application::Run()` にある `ClearDrawScreen()` / `ScreenFlip()` を `Renderer` へ移す。
  - 図形、半透明、簡易文字、画面上デバッグテキスト。
- [ ] **ゲーム側からの終了要求**

**完了条件**: キーとパッドの両方で、図形が同じ速さで動く。処理落ちしても 1 更新の移動量が変わらない。

### M2: 一周する

- [ ] **Scene Manager**
  - Change / Push / Pop を予約制にし、フレーム先頭で反映する。
  - Change は新シーンの `Initialize()` → 旧シーンの `Terminate()` の順に行う。`Terminate()` で BGM を操作しない。
- [ ] **ポーズの重ね表示**（更新は最上段だけ、描画は下から全段）
- [ ] **単色フェード**

**完了条件**: 仮画面で 10 周でき、`Initialize()` と `Terminate()` の回数が一致する。自分の `Update()` 内で Change しても落ちない。

### M3: 図形で遊べる

- [ ] **Collision**（円・AABB・点）
- [ ] **2D Camera**（追従、ズーム、座標変換）
- [ ] **判定枠のデバッグ表示**
- [ ] **ゲーム本体**（敵・弾・スコアは `Sandbox` 側に置く）

**完了条件**: 勝ち負けが成立する。弾がすり抜けない。

### M4: 絵と文字

- [ ] **アセットの基準パス**（最初に決める）
- [ ] **Handle Wrapper（RAII）**
- [ ] **Resource Cache**
- [ ] **スプライト描画**（分割画像、コマアニメーション、ブレンド状態の復元）
- [ ] **Font Renderer**（ハンドルのキャッシュ、左・中央・右揃え）

**完了条件**: 10 周後の生存ハンドル数が初回と同じ。ファイル欠落時はパス付きのエラーになる。

### M5: 音

- [ ] **Mixer**（Master / BGM / SE。Voice は分類の枠だけ用意する）
- [ ] **BGM**（ループ、クロスフェード。音量が中間でへこまないよう補正する）
- [ ] **SE**（同時再生数の制限、再生完了検知。鳴り終わるまで `Audio` が素材を保持する）

**完了条件**: シーンが遷移しても決定音と BGM が途切れない。音量変更がすぐ反映される。

### M6: 画面と中断

- [ ] **Window / Virtual Screen**
  - ウィンドウ・全画面の切替、縦横比維持、マウス座標の一致。方式は M1 の実験結果で決める。
  - `Window` の `DxLibSystem` 依存をコード上で表現するか（コンストラクタで `DxLibSystem&` を受け取るなど）を判断する。
- [ ] **自動ポーズ**（フォーカス喪失、パッド切断）

**完了条件**: 10 回切り替えても素材が消えず、歪まない。Alt+Tab から戻ってもキーが押しっぱなしにならない。

### M7: 仕上げ

- [ ] **Easing / Tween**
- [ ] **画面揺れ・ヒットストップ**
- [ ] **Release の配布フォルダー**
- [ ] **2 本目の小さなゲーム**

**完了条件**: 「完成の定義」をすべて満たす。

### v1.0 の対象外

| 項目 | 作り始める条件 |
|---|---|
| Async Loader | シーン遷移の読み込みが約 0.5 秒を超えた |
| Draw Queue・Z ソート・バッチ最適化 | 呼び出し順で重なりを表せない、または描画が遅い |
| 可変 FPS | 高リフレッシュレート表示が必要になった |
| 2 画面を混ぜる遷移 | 単色フェードでは足りない |
| 複数パッド | 複数人で遊ぶゲームを作る |
| Vector3 / Matrix | 3D や行列を使うシェーダーを扱う |
| Voice の再生 | ボイス素材を使う |

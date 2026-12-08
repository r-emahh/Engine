* **1. Core / Application（基盤・ライフサイクル）**

* **Application / Main Loop**: `DxLib_Init()`/`DxLib_End()` の隠蔽、終了シグナル監視、メインループ制御

* **Time System**: デルタタイム（Delta Time）計測、FPS固定・可変制御、タイムスケール（スロー・ポーズ）

* **Window / Display**: ウィンドウモード切替、解像度・アスペクト比固定、フォーカス喪失時の処理

* **Debug & Log**: ログファイル出力、画面上デバッグテキスト描画、アサーション（Assert）マクロ





* **2. Scene & Flow（進行・状態管理）**

* **Scene Manager**: スタック構造（Push/Pop）またはステートマシンによるシーン遷移

* **Scene Base**: `Initialize`、`Update`、`Draw`、`Terminate` を持つ基底インターフェース

* **Transition / Fade**: シーン間のフェードイン・アウト制御、遷移中描画のブレンド

* **Pause / Overlay**: ロジック更新停止と描画継続の分離





* **3. Input System（入力抽象化）**

* **State Polling**: キーボード・マウス・パッドの状態更新（毎フレームの生データ取得）

* **Edge Detection**: 押下（Press）、瞬間（Trigger）、離脱（Release）、長押し（Hold）の判定

* **Virtual Input (Action Mapping)**: 物理キーとゲーム内アクション（「Jump」「Attack」「Horizontal Axis」など）の紐付け

* **Multi-Device Handling**: 接続・切断検知、複数ゲームパッドのID識別





* **4. Resource Management（アセット管理・メモリ安全）**

* **Resource Cache**: ファイルパスをキーにしたハンドルの重複ロード防止（参照カウント/スマートポインタ）

* **Handle Wrapper**: DXLibの生ハンドル（`int`）のRAIIカプセル化（デストラクタでの自動削除）

* **Scope / Scene Pool**: シーン単位での一括解放（リソーススコープ）

* **Async Loader**: 別スレッドでのバックグラウンド読み込み制御





* **5. Rendering Pipeline（描画制御）**

* **Virtual Screen / Backbuffer**: 仮想解像度への描画と、実画面へのスケーリング（レターボックス描画）

* **Draw Queue & Sorting**: Zソート（描画順序）、ブレンドモード・シェーダー切り替えのバッチ最適化

* **2D Camera**: ワールド座標からスクリーン座標への変換、ズーム、オフセット、画面揺れ（Shake）

* **Font Renderer**: DXLibフォントハンドルのキャッシュ、位置揃え（Align）付き文字列描画





* **6. Audio System（サウンド制御）**

* **Mixer & Channels**: Master / BGM / SE / Voice ごとのカテゴリ別音量管理

* **Play Control**: BGMループ、クロスフェード、SEの同時再生数制限

* **Sound Handle Pool**: サウンドハンドルの重複防止と再生完了検知





* **7. Math & Utilities（共通算術・便利機能）**

* **Vector / Matrix**: `Vector2`, `Vector3`, `Matrix` 等の算術演算ライブラリ（DXLib型との相互変換含む）DirectXTKの `SimpleMath`を応用できるかも

* **Collision / Geometry**: AABB、円、交差判定

* **Easing / Tween**: アニメーション用の補間関数群（Linear, EaseIn, EaseOut 等）

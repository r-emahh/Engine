# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Working Rules

- ソースコード・プロジェクトファイルを直接変更しない。レビュー・指摘・修正案(コード例の提示)に留め、実装はユーザーが行う。

## Coding Conventions

- Comments in Japanese.
- Indent with tabs.
- Warnings are errors (`/W4` + `TreatWarningAsError`); new code must compile warning-free.

## Project Purpose

DXライブラリを用いた自作フレームワークの作成。以下のモジュールを作成する(詳細は `Project.md`)。

1. **Core / Application**: `DxLib_Init`/`DxLib_End`の隠蔽、終了シグナル監視、メインループ制御 / Time System(デルタタイム、FPS固定・可変、タイムスケール) / Window・Display(モード切替、解像度・アスペクト比固定、フォーカス喪失処理) / Debug & Log(ログ出力、画面上デバッグテキスト、Assertマクロ)
2. **Scene & Flow**: Scene Manager(Push/Popスタックまたはステートマシン) / Scene Base(`Initialize`・`Update`・`Draw`・`Terminate`) / Transition・Fade / Pause・Overlay(更新停止と描画継続の分離)
3. **Input System**: State Polling / Edge Detection(Press・Trigger・Release・Hold) / Action Mapping(物理キーとアクションの紐付け) / Multi-Device(接続・切断検知、パッドID識別)
4. **Resource Management**: Resource Cache(パスキー、重複ロード防止、参照カウント/スマートポインタ) / Handle Wrapper(生`int`ハンドルのRAII化) / Scope・Scene Pool(シーン単位の一括解放) / Async Loader
5. **Rendering Pipeline**: Virtual Screen(仮想解像度、レターボックス) / Draw Queue & Sorting(Zソート、ブレンド・シェーダー切替のバッチ最適化) / 2D Camera(座標変換、ズーム、Shake) / Font Renderer(ハンドルキャッシュ、Align付き描画)
6. **Audio System**: Mixer(Master/BGM/SE/Voice別音量) / Play Control(BGMループ、クロスフェード、SE同時再生数制限) / Sound Handle Pool(重複防止、再生完了検知)
7. **Math & Utilities**: Vector2/Vector3/Matrix(DXLib型との相互変換) / Collision(AABB、円、点) / Easing・Tween

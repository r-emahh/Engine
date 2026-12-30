# Zero

DxLib を使った自作の 2D ゲームフレームワーク。

- `Zero`: フレームワーク本体(静的ライブラリ)
- `Sandbox`: Zero を使って動作を確かめるゲーム

## 必要なもの

- Visual Studio 2026(ワークロード「C++ によるデスクトップ開発」)
- DxLib 3.25a(VC 用): https://dxlib.xsrv.jp/dxdload.html

## セットアップ

DxLib を展開し、`C:\DxLib_VC` に置く。この場所なら追加の設定はいらない。

別の場所に置く場合は、環境変数 `DxLibDir` に「プロジェクトに追加すべきファイル_VC用」フォルダーのパスを設定する。

```powershell
setx DxLibDir "D:\Libs\DxLib_VC\プロジェクトに追加すべきファイル_VC用"
```

設定したあとは Visual Studio を再起動する。

## ビルドと実行

1. `Zero.slnx` を開く。
2. 構成を `Debug` または `Release`、プラットフォームを `x64` にする。
3. `Sandbox` をスタートアップ プロジェクトに設定し、F5 で実行する。

## 困ったとき

`'DxLib.h': No such file or directory`(C1083)が出たら、DxLib の場所が合っていない。`DxLibDir` のパスに `DxLib.h` があるか確認する。
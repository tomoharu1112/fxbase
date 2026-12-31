# FxBase（エフェクトの外身）

## フォルダの中身
| ファイル | 役目 | 編集する？ |
|---|---|---|
| Source/effects/*.h | エフェクトの中身 | する |
| Source/CurrentEffect.h | ビルドするエフェクトを選ぶ | 切り替えるとき |
| Source/Effect.h | 共通の型 | しない |
| Source/PluginProcessor.cpp | DAW・アプリとの接続 | しない |

## ビルド
C:\dev\fxbase に置いてVS Codeで開く → 信頼する → Kit: Visual Studio ... amd64 → Variant: Release → F7
初回はJUCEをダウンロードするので時間がかかる。
実行: build\FxBase_artefacts\Release\Standalone\FxBase.exe

## 新しいエフェクトの作り方
1. effects/MyEffect.h をコピーして、ファイル名とクラス名を変える
2. CurrentEffect.h の2行を、その名前にする
3. prepare と process を書く。つまみは addKnob で足す

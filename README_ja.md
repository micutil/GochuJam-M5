<p align="center">
  <img src="images/gochujam-icon.png" alt="GochuJam M5 Icon" width="88" valign="middle" />
  <img src="images/gochujam-logo.png" alt="GochuJam M5 (コチュジャム)" height="88" valign="middle" />
</p>

[English](README.md) | [日本語](README_ja.md) | [한국어](README_ko.md) | [サンプル (Sample.md)](Sample.md)

**GochuJam M5（コチュジャム）** は、`IJM5Stack` の LCD・タッチパネル・CardKB・MicJack 機能をベースに、ハングル表示とハングル入力（IME）に対応した M5Stack / ESP32 向け IchigoJam BASIC 互換環境です。

## 主な特徴
- **16×16 ハングル音節リアルタイム合成（`gj_hangul_font.h`）**:
  - 巨大なフォント ROM を持たずに、現代ハングル全 11,172 音節（`U+AC00..U+D7A3`）と互換字母（`U+3131..U+3163`）を 16×16 ドットで描画します。
  - 標準画面サイズは `20×15`（`320×240 px`）で、M5Stack Core / Core2 / CoreS3 / ILI9341 にぴったり表示され、`?"MJ SCREEN <W> <H>"` で画面サイズも変更できます。
- **多彩なハングル IME（`gj_hangul_ime.h`）**:
  - `?"MJ IM0"`（`ASCII`）：標準の英数字・BASIC コマンド入力モード
  - `?"MJ IM1"`（`로마자`）：ローマ字ハングル入力（`x`=`ㅇ`、`gg/dd/bb/kk/tt/pp/ss/jj` 濃音、21母音対応）
  - `?"MJ IM2"`（`2벌식-IJ`）：2ボル式（大文字＝ハングル、小文字＝英字：IchigoJam / IJMonitor 向け）
  - `?"MJ IM3"`（`2벌식`）：標準 2ボル式（小文字＝ハングル、大文字＝英字）
  - `?"MJ IM4"`（`로마자-SHIFT`）：ローマ字 Shift 濃音対応（小文字で濃音 `ㄲ/ㄸ/ㅃ/ㅆ/ㅉ` 入力）
  - `Tab` / `Ctrl+K`（`0x0B`）：ASCII モードと直前のハングル IME をワンタッチで切り替えられます。
- **サンプルプログラム（`samples/`）**:
  - `samples/ko_quiz.bas`：カタカナ出題・ハングル 4択クイズ（kidspod.club：`?"MJ GKP 2258"`）
  - `samples/ko_phrase.bas`：韓国語フレーズ帳＆今日の運勢おみくじ（kidspod.club：`?"MJ GKP 2259"`）
  - <img src="images/gochujam-samples.png" alt="GochuJam M5 サンプル実行画面イメージ" width="640" />
- **IchigoJam BASIC + MicJack + CardKB + タッチ UI**:
  - IchigoJam BASIC 命令（`PRINT`, `LIST`, `SAVE`/`LOAD`, `OUT`/`IN`/`ANA`/`PWM`/`LED`/`BEEP`/`PLAY`/`I2C` 等）をフルサポート
  - CardKB (I2C)、Web キーボード（`MJ APC` / `MJ SVR`）、画面タッチパッド（`GJ PAD`）、外付け SPI LCD（`MJ EXTLCD`）、microSD（`MJ SDLOAD` / `MJ SDSAVE`）、kidspod.club（`MJ GKP` / `MJ PKP`）に対応。


## Web インストーラ
Chrome / Edge を使ってブラウザ上から直接ファームウェアを書き込めます：
- **GochuJam M5 Web Installer**: https://micutil.github.io/GochuJam-M5/
  *（GitHub リポジトリの `Settings > Pages` で `Branch: main` / `Folder: /docs` を設定すると公開されます）*

## ビルド方法（`arduino-cli`）
`arduino-cli` と、`m5stack:esp32` ボードパッケージ、および `M5Unified` / `M5GFX` / `NimBLE-Arduino` ライブラリが必要です。

### 1. 単体ビルド例（M5Stack Core2 4K 版）
```bash
cd ijm5stack
arduino-cli compile \
  --fqbn m5stack:esp32:core2:PSRAM=disabled,PartitionScheme=huge_app \
  --output-dir build/m5stack_core2_4k \
  --build-property "compiler.c.extra_flags=-DC99 -DIJ_BOARD_CORE2 -DIJ_4K_MODE=1 -I$(pwd)/src -I$(cd ../IchigoJam_BASIC && pwd) -I$(cd ../console/src && pwd)" \
  --build-property "compiler.cpp.extra_flags=-DC99 -DIJ_BOARD_CORE2 -DIJ_4K_MODE=1 -I$(pwd)/src -I$(cd ../IchigoJam_BASIC && pwd) -I$(cd ../console/src && pwd)" \
  .
```

### 2. Web インストーラ用バイナリ＆マニフェストの一括ビルド
```bash
python3 docs/build_firmware.py m5stack_core2_4k m5stack_cores3_4k m5stack_core_4k m5cardputer_4k m5stickc_plus2_4k generic_esp32_4k_ili9341
```

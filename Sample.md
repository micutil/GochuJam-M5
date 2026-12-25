<p align="center">
  <img src="images/gochujam-icon.png" alt="GochuJam M5 Icon" width="72" valign="middle" />
  <img src="images/gochujam-logo.png" alt="GochuJam M5" height="72" valign="middle" />
</p>

# Sample Programs

[English README](README.md) | [日本語 README](README_ja.md) | [한국어 README](README_ko.md)

GochuJam M5 用のサンプルプログラム一覧と、実機へのダウンロード・実行方法です。

<p align="center">
  <img src="images/gochujam-samples.png" alt="GochuJam M5 Sample Screen Preview" width="760" />
</p>

---

## 1. サンプル一覧（`samples/`）

| ファイル | 内容 | kidspod.club 番号 | 実行後の操作 |
| :--- | :--- | :--- | :--- |
| [ko_quiz.bas](samples/ko_quiz.bas) | カタカナ出題・ハングル 4択クイズ（全5問） | `2258` | `1`〜`4` キーで回答 |
| [ko_phrase.bas](samples/ko_phrase.bas) | 韓国語フレーズ帳（挨拶・カフェ・買い物）＆おみくじ | `2259` | `1`〜`4` キーで選択、`0` で終了 |
| [ko_memo.bas](samples/ko_memo.bas) | `RUN` 中に `Tab` でハングル/英字を切り替えて入力できるミニメモ帳 | `2262` | `Tab` で KO/EN 切替、`ESC` で終了 |

---

## 2. ダウンロードして実行する方法

### A. `kidspod.club` からダウンロードする（`MJ GKP`）
Wi-Fi 接続後、kidspod.club のプログラム番号を指定して読み込めます。

```basic
?"MJ CON <SSID> <PASSWORD>"
```

- **韓国語 4択クイズ（Slot 0 に保存して実行）**
  ```basic
  ?"MJ GKP 2258"
  SAVE 0
  RUN
  ```
- **韓国語フレーズ帳＆おみくじ（Slot 1 に保存して実行）**
  ```basic
  ?"MJ GKP 2259"
  SAVE 1
  RUN
  ```
※ 自分のプログラムを kidspod.club に登録する場合は `?"MJ PKP <番号>"` を使用します。

### B. Web URL（GitHub など）から直接ダウンロードする（`MJ GETS`）
UTF-8 の `.bas` ファイルを置いた公開 URL から直接ダウンロードできます。

```basic
?"MJ CON <SSID> <PASSWORD>"
?"MJ GETS https://raw.githubusercontent.com/micutil/GochuJam-M5/main/samples/ko_quiz.bas"
SAVE 0
RUN
```

```basic
?"MJ GETS https://raw.githubusercontent.com/micutil/GochuJam-M5/main/samples/ko_phrase.bas"
SAVE 1
RUN
```
> **Note**: リポジトリが Private の間は GitHub の raw URL へ匿名アクセスできないため、公開（Public）後または公開サーバーに配置した URL でご利用ください。

### C. microSD カードから読み込む（`MJ SDLOAD`）
PC/Mac で microSD カード（ルートまたは `/files/`）に `.bas` ファイルをコピーし、M5Stack に挿して読み込みます。

```basic
?"MJ SDLOAD ko_quiz.bas"
RUN
```

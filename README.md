# GochuJam M5 (`고추Jam`)

[English](README.md) | [日本語](README_ja.md) | [한국어](README_ko.md) | [Samples](Sample.md)

**GochuJam M5 (`고추Jam`)** is a Hangul-capable IchigoJam BASIC compatible environment for M5Stack / ESP32 devices, built on the `IJM5Stack` LCD, touch, CardKB, and MicJack platform.

## Key Features
- **16×16 Hangul Syllable Synthesis (`gj_hangul_font.h`)**:
  - Renders all 11,172 modern Hangul syllables (`U+AC00..U+D7A3`) and compatibility Jamo (`U+3131..U+3163`) on a 16×16 dot grid without needing huge ROM tables.
  - Default screen size is `20×15` (`320×240 px`), fitting M5Stack Core / Core2 / CoreS3 / ILI9341 natively, and expandable via `?"MJ SCREEN <W> <H>"` within the 768-cell VRAM.
- **Multi-Mode Hangul IME (`gj_hangul_ime.h`)**:
  - `?"MJ IM0"` (`ASCII`): Standard English / BASIC command mode
  - `?"MJ IM1"` (`ROMAJA`): Romaja Hangul input (`x`=`ㅇ`, `gg/dd/bb/kk/tt/pp/ss/jj` double consonants, 21 vowels)
  - `?"MJ IM2"` (`2BEOL-IJ`): Korean 2-Beolsik (Uppercase = Hangul, Lowercase = English, for IJMonitor/IchigoJam style)
  - `?"MJ IM3"` (`2BEOL`): Standard Korean 2-Beolsik (Lowercase = Hangul, Uppercase = English)
  - `?"MJ IM4"` (`ROMS`): Romaja with Shift (Lowercase = tense consonants `ㄲ/ㄸ/ㅃ/ㅆ/ㅉ`)
  - `Tab` / `Ctrl+K` (`0x0B`): Quick toggle between ASCII and your preferred Hangul IME mode.
- **Samples (`samples/`)**:
  - `samples/ko_quiz.bas`: Katakana-to-Hangul 4-choice quiz (`?"MJ GKP 2258"` on kidspod.club)
  - `samples/ko_phrase.bas`: Korean phrasebook & omikuji (`?"MJ GKP 2259"` on kidspod.club)
- **IchigoJam BASIC + MicJack + CardKB + Touch UI**:
  - Full IchigoJam BASIC compatibility (`PRINT`, `LIST`, `SAVE`/`LOAD`, `OUT`/`IN`/`ANA`/`PWM`/`LED`/`BEEP`/`PLAY`/`I2C`)
  - CardKB (I2C), Web Keyboard (`MJ APC` / `MJ SVR`), Touch Pads (`GJ PAD`), External SPI LCD (`MJ EXTLCD`), microSD (`MJ SDLOAD` / `MJ SDSAVE`), kidspod.club (`MJ GKP` / `MJ PKP`).

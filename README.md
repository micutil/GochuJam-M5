# GochuJam M5 (`GochuJam-M5`)

**GochuJam M5** is a Hangul-capable IchigoJam BASIC compatible environment for M5Stack / ESP32 devices, built on the `IJM5Stack` LCD, touch, CardKB, and MicJack platform.

## Key Features
- **16×16 Hangul Syllable Synthesis (`gj_hangul_font.h`)**:
  - Renders all 11,172 modern Hangul syllables (`U+AC00..U+D7A3`) and compatibility Jamo (`U+3131..U+3163`) on a 16×16 dot grid without needing huge ROM tables.
  - Default screen size is `20×15` (`320×240 px`), fitting M5Stack Core / Core2 / CoreS3 / ILI9341 natively, and expandable up to `24×16` (`384×256 px`) or `16×24` (`256×384 px`) within the 768-cell VRAM.
- **Dual Hangul IME (`gj_hangul_ime.h`)**:
  - `?"MJ IME 0"` (or `ASCII`): Standard English / BASIC command mode
  - `?"MJ IME 1"` (or `ROMAJA`): Romaja Hangul input (e.g. `han` → `한`, `geul` → `글`, `annyeong` → `안녕`)
  - `?"MJ IME 2"` (or `2BEOL`): Korean 2-Beolsik QWERTY input
  - `Ctrl+K` (`0x0B`): Quickly cycle IME mode (`0 → 1 → 2 → 0`) from Serial, CardKB, or Cardputer.
- **IchigoJam BASIC + MicJack + CardKB + Touch UI**:
  - Full IchigoJam BASIC compatibility (`PRINT`, `LIST`, `SAVE`/`LOAD`, `OUT`/`IN`/`ANA`/`PWM`/`LED`/`BEEP`/`PLAY`/`I2C`)
  - CardKB (I2C), Web Keyboard (`MJ APC` / `MJ SVR`), Touch Pads (`GJ PAD`), External SPI LCD (`MJ EXTLCD`), Screen Layout (`MJ SCREEN`, `GJ SCRPOS`, `GJ ZOOM`, `GJ MARGIN`, `GJ GAP`).

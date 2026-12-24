# GochuJam M5 (`고추Jam`)

[English](README.md) | [日本語](README_ja.md) | [한국어](README_ko.md) | [샘플 (Sample.md)](Sample.md)

**GochuJam M5 (고추Jam)** 는 `IJM5Stack`의 LCD, 터치, CardKB, MicJack 플랫폼을 기반으로 한글 출력과 한글 입력(IME)을 지원하는 M5Stack / ESP32용 IchigoJam BASIC 호환 환경입니다.

## 주요 기능
- **16×16 한글 음절 실시간 조합 (`gj_hangul_font.h`)**:
  - 대용량 폰트 ROM 없이 현대 한글 11,172자(`U+AC00..U+D7A3`)와 호환 자모(`U+3131..U+3163`)를 16×16 도트로 깔끔하게 렌더링합니다.
  - 기본 화면 크기는 `20×15`(`320×240 px`)이며, `?"MJ SCREEN <W> <H>"` 명령으로 화면 크기를 조절할 수 있습니다.
- **다양한 한글 입력기 IME (`gj_hangul_ime.h`)**:
  - `?"MJ IM0"` (`ASCII`): 기본 영문 / BASIC 명령어 입력 모드
  - `?"MJ IM1"` (`로마자`): 로마자 한글 입력 (`x`=`ㅇ`, `gg/dd/bb/kk/tt/pp/ss/jj` 쌍자음, 21개 모음 지원)
  - `?"MJ IM2"` (`2벌식-IJ`): 두벌식 (대문자=한글, 소문자=영문: IchigoJam / IJMonitor 스타일)
  - `?"MJ IM3"` (`2벌식`): 표준 두벌식 (소문자=한글, 대문자=영문)
  - `?"MJ IM4"` (`로마자-SHIFT`): 로마자 Shift 쌍자음 모드 (소문자로 `ㄲ/ㄸ/ㅃ/ㅆ/ㅉ` 입력)
  - `Tab` / `Ctrl+K` (`0x0B`): ASCII 모드와 마지막 한글 IME 모드를 간편하게 전환합니다.
- **샘플 프로그램 (`samples/`)**:
  - `samples/ko_quiz.bas`: 일본어 가타카나 문제 · 한글 4지선다 퀴즈 (kidspod.club: `?"MJ GKP 2258"`)
  - `samples/ko_phrase.bas`: 한국어 회화 표현집 & 오늘의 운세 (kidspod.club: `?"MJ GKP 2259"`)
- **IchigoJam BASIC + MicJack + CardKB + 터치 UI**:
  - IchigoJam BASIC 호환 명령어(`PRINT`, `LIST`, `SAVE`/`LOAD`, `OUT`/`IN`/`ANA`/`PWM`/`LED`/`BEEP`/`PLAY`/`I2C` 등) 전체 지원
  - CardKB (I2C), 웹 키보드(`MJ APC` / `MJ SVR`), 터치 패드(`GJ PAD`), 외장 SPI LCD(`MJ EXTLCD`), microSD(`MJ SDLOAD` / `MJ SDSAVE`), kidspod.club(`MJ GKP` / `MJ PKP`) 지원.

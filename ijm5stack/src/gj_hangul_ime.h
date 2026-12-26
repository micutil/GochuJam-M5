#ifndef __GJ_HANGUL_IME_H__
#define __GJ_HANGUL_IME_H__

#include <stdint.h>

// Push raw byte directly to key ring (implemented in keyboard.h)
static void gj_ime_raw_push(unsigned char ch);

// IME mode: 0 = OFF (ASCII), 1 = Romaja, 2 = 2-Beolsik (IJMonitor), 3 = 2-Beolsik (Standard), 4 = Romaja (IJMonitor Shift=Double)
static volatile uint8_t g_gj_ime_mode = 0;
static volatile uint8_t g_gj_ime_pref = 1; // Preferred Hangul mode toggled by Tab/Ctrl+K (1..4)

// Composition state
static int8_t g_ime_cho = -1;  // 0..18
static int8_t g_ime_jung = -1; // 0..20
static int8_t g_ime_jong = 0;  // 0..27
static uint8_t g_ime_has_char = 0;
static char g_rom_buf[6];
static uint8_t g_rom_len = 0;

static void gj_ime_push_utf16(uint16_t u16) {
  if (u16 < 0x80) {
    gj_ime_raw_push((unsigned char)u16);
  } else if (u16 < 0x800) {
    gj_ime_raw_push((unsigned char)(0xC0 | (u16 >> 6)));
    gj_ime_raw_push((unsigned char)(0x80 | (u16 & 0x3F)));
  } else {
    gj_ime_raw_push((unsigned char)(0xE0 | (u16 >> 12)));
    gj_ime_raw_push((unsigned char)(0x80 | ((u16 >> 6) & 0x3F)));
    gj_ime_raw_push((unsigned char)(0x80 | (u16 & 0x3F)));
  }
}

static uint16_t gj_ime_current_code(void) {
  static const uint16_t kChoCompat[19] = {
    0x3131,0x3132,0x3134,0x3137,0x3138,0x3139,0x3141,0x3142,0x3143,
    0x3145,0x3146,0x3147,0x3148,0x3149,0x314A,0x314B,0x314C,0x314D,0x314E
  };
  if (g_ime_cho >= 0 && g_ime_jung >= 0) {
    return (uint16_t)(0xAC00 + (g_ime_cho * 21 + g_ime_jung) * 28 + g_ime_jong);
  }
  if (g_ime_cho >= 0) return kChoCompat[g_ime_cho];
  if (g_ime_jung >= 0) return (uint16_t)(0x314F + g_ime_jung);
  return 0;
}

static void gj_ime_emit_update(void) {
  if (g_ime_has_char) {
    gj_ime_raw_push('\b');
    g_ime_has_char = 0;
  }
  uint16_t code = gj_ime_current_code();
  if (code) {
    gj_ime_push_utf16(code);
    g_ime_has_char = 1;
  }
}

static void gj_ime_commit(void) {
  g_ime_cho = -1;
  g_ime_jung = -1;
  g_ime_jong = 0;
  g_ime_has_char = 0;
  g_rom_len = 0;
}

static int gj_ime_combine_jung(int j1, int j2) {
  if (j1 == 8  && j2 == 0)  return 9;  // ㅗ + ㅏ = ㅘ
  if (j1 == 8  && j2 == 1)  return 10; // ㅗ + ㅐ = ㅙ
  if (j1 == 8  && j2 == 20) return 11; // ㅗ + ㅣ = ㅚ
  if (j1 == 13 && j2 == 4)  return 14; // ㅜ + ㅓ = ㅝ
  if (j1 == 13 && j2 == 5)  return 15; // ㅜ + ㅔ = ㅞ
  if (j1 == 13 && j2 == 20) return 16; // ㅜ + ㅣ = ㅟ
  if (j1 == 18 && j2 == 20) return 19; // ㅡ + ㅣ = ㅢ
  return -1;
}

// Choseong (0..18) -> Jongseong (1..27), or 0 if invalid as jongseong (ㄸ,ㅃ,ㅉ)
static int gj_ime_cho_to_jong(int cho) {
  static const int8_t kMap[19] = {
    1, 2, 4, 7, 0, 8, 16, 17, 0, 19, 20, 21, 22, 0, 23, 24, 25, 26, 27
  };
  return (cho >= 0 && cho < 19) ? kMap[cho] : 0;
}

// Jongseong (1..27) -> Choseong (0..18)
static int gj_ime_jong_to_cho(int jong) {
  static const int8_t kMap[28] = {
    -1, 0, 1, -1, 2, -1, -1, 3, 5, -1, -1, -1, -1, -1, -1, -1,
    6, 7, -1, 9, 10, 11, 12, 14, 15, 16, 17, 18
  };
  return (jong > 0 && jong < 28) ? kMap[jong] : -1;
}

static int gj_ime_combine_jong(int j1, int j2_cho) {
  int j2 = gj_ime_cho_to_jong(j2_cho);
  if (j1 == 1  && j2 == 19) return 3;  // ㄱ+ㅅ=ㄳ
  if (j1 == 4  && j2 == 22) return 5;  // ㄴ+ㅈ=ㄵ
  if (j1 == 4  && j2 == 27) return 6;  // ㄴ+ㅎ=ㄶ
  if (j1 == 8  && j2 == 1)  return 9;  // ㄹ+ㄱ=ㄺ
  if (j1 == 8  && j2 == 16) return 10; // ㄹ+ㅁ=ㄻ
  if (j1 == 8  && j2 == 17) return 11; // ㄹ+ㅂ=ㄼ
  if (j1 == 8  && j2 == 19) return 12; // ㄹ+ㅅ=ㄽ
  if (j1 == 8  && j2 == 25) return 13; // ㄹ+ㅌ=ㄾ
  if (j1 == 8  && j2 == 26) return 14; // ㄹ+ㅍ=ㄿ
  if (j1 == 8  && j2 == 27) return 15; // ㄹ+ㅎ=ㅀ
  if (j1 == 17 && j2 == 19) return 18; // ㅂ+ㅅ=ㅄ
  return 0;
}

static void gj_ime_split_jong(int jong, int* out_rem, int* out_cho) {
  struct { uint8_t j, rem, cho; } const kPairs[] = {
    {3,1,9}, {5,4,12}, {6,4,18}, {9,8,0}, {10,8,6}, {11,8,7},
    {12,8,9}, {13,8,16}, {14,8,17}, {15,8,18}, {18,17,9}
  };
  for (unsigned i = 0; i < sizeof(kPairs)/sizeof(kPairs[0]); i++) {
    if (kPairs[i].j == jong) {
      *out_rem = kPairs[i].rem;
      *out_cho = kPairs[i].cho;
      return;
    }
  }
  *out_rem = 0;
  *out_cho = gj_ime_jong_to_cho(jong);
}

static void gj_ime_input_jamo(int is_vowel, int id) {
  if (!is_vowel) {
    // Consonant (cho id 0..18)
    if (g_ime_cho >= 0 && g_ime_jung >= 0) {
      if (g_ime_jong == 0) {
        int j = gj_ime_cho_to_jong(id);
        if (j > 0) {
          g_ime_jong = (int8_t)j;
          gj_ime_emit_update();
          return;
        }
      } else {
        int cj = gj_ime_combine_jong(g_ime_jong, id);
        if (cj > 0) {
          g_ime_jong = (int8_t)cj;
          gj_ime_emit_update();
          return;
        }
      }
    }
    // Start new syllable
    gj_ime_commit();
    g_ime_cho = (int8_t)id;
    gj_ime_emit_update();
  } else {
    // Vowel (jung id 0..20)
    if (g_ime_cho >= 0 && g_ime_jung < 0) {
      g_ime_jung = (int8_t)id;
      gj_ime_emit_update();
      return;
    }
    if (g_ime_cho >= 0 && g_ime_jung >= 0 && g_ime_jong == 0) {
      int comb = gj_ime_combine_jung(g_ime_jung, id);
      if (comb >= 0) {
        g_ime_jung = (int8_t)comb;
        gj_ime_emit_update();
        return;
      }
    }
    if (g_ime_cho >= 0 && g_ime_jung >= 0 && g_ime_jong > 0) {
      int rem = 0, next_cho = -1;
      gj_ime_split_jong(g_ime_jong, &rem, &next_cho);
      if (next_cho >= 0) {
        g_ime_jong = (int8_t)rem;
        gj_ime_emit_update();
        gj_ime_commit();
        g_ime_cho = (int8_t)next_cho;
        g_ime_jung = (int8_t)id;
        gj_ime_emit_update();
        return;
      }
    }
    // Standalone vowel (using ㅇ = 11 if Romaja, or standalone jamo)
    gj_ime_commit();
    g_ime_jung = (int8_t)id;
    gj_ime_emit_update();
  }
}

static int gj_ime_backspace(void) {
  if (!g_ime_has_char) return 0;
  if (g_ime_jong > 0) {
    int rem = 0, dummy = -1;
    gj_ime_split_jong(g_ime_jong, &rem, &dummy);
    g_ime_jong = (int8_t)rem;
    gj_ime_emit_update();
  } else if (g_ime_jung >= 0) {
    g_ime_jung = -1;
    if (g_ime_cho < 0) {
      gj_ime_raw_push('\b');
      g_ime_has_char = 0;
    } else {
      gj_ime_emit_update();
    }
  } else if (g_ime_cho >= 0) {
    g_ime_cho = -1;
    gj_ime_raw_push('\b');
    g_ime_has_char = 0;
  } else {
    return 0;
  }
  g_rom_len = 0;
  return 1;
}

// 2-Beolsik mapping (swap_case=1 for IJMonitor uppercase-default)
static int gj_ime_handle_2beol(unsigned char ch, int swap_case) {
  if (swap_case) {
    if (ch >= 'a' && ch <= 'z') ch = ch - 'a' + 'A';
    else if (ch >= 'A' && ch <= 'Z') ch = ch - 'A' + 'a';
  }
  struct { char k; uint8_t is_v; uint8_t id; } const kTbl[] = {
    {'r',0,0}, {'R',0,1}, {'s',0,2}, {'e',0,3}, {'E',0,4}, {'f',0,5}, {'a',0,6},
    {'q',0,7}, {'Q',0,8}, {'t',0,9}, {'T',0,10}, {'d',0,11}, {'w',0,12}, {'W',0,13},
    {'c',0,14}, {'z',0,15}, {'x',0,16}, {'v',0,17}, {'g',0,18},
    {'k',1,0}, {'o',1,1}, {'i',1,2}, {'O',1,3}, {'j',1,4}, {'p',1,5},
    {'u',1,6}, {'P',1,7}, {'h',1,8}, {'y',1,12}, {'n',1,13}, {'b',1,17}, {'m',1,18}, {'l',1,20}
  };
  for (unsigned i = 0; i < sizeof(kTbl)/sizeof(kTbl[0]); i++) {
    if (kTbl[i].k == (char)ch) {
      gj_ime_input_jamo(kTbl[i].is_v, kTbl[i].id);
      return 1;
    }
  }
  // Fallback: keys without Shift variants (s,f,a,d,c,z,x,v,g,k,i,j,u,h,y,n,b,m,l)
  if (ch >= 'A' && ch <= 'Z') {
    char lc = (char)(ch - 'A' + 'a');
    if (lc != 'r' && lc != 'e' && lc != 'q' && lc != 't' && lc != 'w' && lc != 'o' && lc != 'p') {
      for (unsigned i = 0; i < sizeof(kTbl)/sizeof(kTbl[0]); i++) {
        if (kTbl[i].k == lc) {
          gj_ime_input_jamo(kTbl[i].is_v, kTbl[i].id);
          return 1;
        }
      }
    }
  }
  return 0;
}

static void gj_ime_rom_feed_vowel(int vid) {
  if (g_ime_cho < 0 && g_ime_jung < 0) {
    g_ime_cho = 11; // ㅇ silent initial
  }
  gj_ime_input_jamo(1, vid);
}

// Romaja Hangul input (shift_double=1: lowercase letters act as double consonants for IJMonitor Shift)
static int gj_ime_handle_romaja(unsigned char ch, int shift_double) {
  int is_lower = (ch >= 'a' && ch <= 'z');
  if (ch >= 'A' && ch <= 'Z') ch = ch - 'A' + 'a';
  if (ch < 'a' || ch > 'z') return 0;

  if (shift_double && is_lower) {
    int dcid = -1;
    switch (ch) {
      case 'g': case 'k': dcid = 1; break;  // ㄲ
      case 'd': case 't': dcid = 4; break;  // ㄸ
      case 'b': case 'p': dcid = 8; break;  // ㅃ
      case 's':           dcid = 10; break; // ㅆ
      case 'j':           dcid = 13; break; // ㅉ
    }
    if (dcid >= 0) {
      gj_ime_input_jamo(0, dcid);
      g_rom_len = 0;
      return 1;
    }
  }

  // Special: "ng" after vowel -> replace jongseong ㄴ(4) with ㅇ(21)
  if (g_rom_len == 1 && g_rom_buf[0] == 'n' && ch == 'g' && g_ime_cho >= 0 && g_ime_jung >= 0 && g_ime_jong == 4) {
    g_ime_jong = 21; // ㅇ
    gj_ime_emit_update();
    g_rom_len = 0;
    return 1;
  }

  // Multi-char consonants: ch, kk/gg, tt/dd, pp/bb, ss, jj
  if (g_rom_len == 1) {
    char p = g_rom_buf[0];
    if (p == 'c' && ch == 'h') { gj_ime_backspace(); gj_ime_input_jamo(0, 14); g_rom_len = 0; return 1; } // ㅊ
    if ((p == 'k' && ch == 'k') || (p == 'g' && ch == 'g')) { gj_ime_backspace(); gj_ime_input_jamo(0, 1);  g_rom_len = 0; return 1; } // ㄲ
    if ((p == 't' && ch == 't') || (p == 'd' && ch == 'd')) { gj_ime_backspace(); gj_ime_input_jamo(0, 4);  g_rom_len = 0; return 1; } // ㄸ
    if ((p == 'p' && ch == 'p') || (p == 'b' && ch == 'b')) { gj_ime_backspace(); gj_ime_input_jamo(0, 8);  g_rom_len = 0; return 1; } // ㅃ
    if (p == 's' && ch == 's') { gj_ime_backspace(); gj_ime_input_jamo(0, 10); g_rom_len = 0; return 1; } // ㅆ
    if (p == 'j' && ch == 'j') { gj_ime_backspace(); gj_ime_input_jamo(0, 13); g_rom_len = 0; return 1; } // ㅉ
  }

  if (g_rom_len == 1) {
    char p = g_rom_buf[0];
    if (p == 'e' && ch == 'o') { g_ime_jung = 4; gj_ime_emit_update(); g_rom_buf[0] = 'E'; return 1; } // eo -> ㅓ
    if (p == 'e' && ch == 'u') { g_ime_jung = 18; gj_ime_emit_update(); g_rom_buf[0] = 'U'; return 1; } // eu -> ㅡ
    if (p == 'U' && ch == 'i') { g_ime_jung = 19; gj_ime_emit_update(); g_rom_len = 0; return 1; } // eui -> ㅢ
    if (p == 'a' && ch == 'e') { g_ime_jung = 1; gj_ime_emit_update(); g_rom_len = 0; return 1; } // ae -> ㅐ
    if (p == 'o' && ch == 'e') { g_ime_jung = 11; gj_ime_emit_update(); g_rom_len = 0; return 1; } // oe -> ㅚ
    if (p == 'u' && ch == 'i') { g_ime_jung = 16; gj_ime_emit_update(); g_rom_len = 0; return 1; } // ui -> ㅟ
    if (p == 'A' && ch == 'e') { g_ime_jung = 3; gj_ime_emit_update(); g_rom_len = 0; return 1; } // yae -> ㅒ
    if (p == 'W' && ch == 'e') { g_ime_jung = 10; gj_ime_emit_update(); g_rom_len = 0; return 1; } // wae -> ㅙ
    if (p == 'Q' && ch == 'o') { g_ime_jung = 14; gj_ime_emit_update(); g_rom_len = 0; return 1; } // weo -> ㅝ
    if (p == 'Y' && ch == 'o') { g_ime_jung = 6; gj_ime_emit_update(); g_rom_len = 0; return 1; } // yeo -> ㅕ
    if (p == 'y') {
      if (ch == 'a') { gj_ime_rom_feed_vowel(2); g_rom_buf[0] = 'A'; return 1; } // ya -> ㅑ (wait e -> ㅒ)
      if (ch == 'e') { gj_ime_rom_feed_vowel(7); g_rom_buf[0] = 'Y'; return 1; } // ye -> ㅖ (wait o -> ㅕ)
      if (ch == 'o') { gj_ime_rom_feed_vowel(12); g_rom_len = 0; return 1; } // yo -> ㅛ
      if (ch == 'u') { gj_ime_rom_feed_vowel(17); g_rom_len = 0; return 1; } // yu -> ㅠ
    }
    if (p == 'w') {
      if (ch == 'a') { gj_ime_rom_feed_vowel(9); g_rom_buf[0] = 'W'; return 1; } // wa -> ㅘ (wait e -> ㅙ)
      if (ch == 'e') { gj_ime_rom_feed_vowel(15); g_rom_buf[0] = 'Q'; return 1; } // we -> ㅞ (wait o -> ㅝ)
      if (ch == 'o') { gj_ime_rom_feed_vowel(14); g_rom_len = 0; return 1; } // wo -> ㅝ
      if (ch == 'i') { gj_ime_rom_feed_vowel(16); g_rom_len = 0; return 1; } // wi -> ㅟ
    }
  }

  g_rom_len = 0;
  // Single vowels
  if (ch == 'a') { gj_ime_rom_feed_vowel(0); g_rom_buf[0] = 'a'; g_rom_len = 1; return 1; }
  if (ch == 'e') { gj_ime_rom_feed_vowel(5); g_rom_buf[0] = 'e'; g_rom_len = 1; return 1; }
  if (ch == 'o') { gj_ime_rom_feed_vowel(8); g_rom_buf[0] = 'o'; g_rom_len = 1; return 1; }
  if (ch == 'u') { gj_ime_rom_feed_vowel(13); g_rom_buf[0] = 'u'; g_rom_len = 1; return 1; }
  if (ch == 'i') { gj_ime_rom_feed_vowel(20); return 1; }
  if (ch == 'y' || ch == 'w') { g_rom_buf[0] = (char)ch; g_rom_len = 1; return 1; }

  // Single consonants
  int cid = -1;
  switch (ch) {
    case 'g': case 'k': cid = 0; break;  // ㄱ
    case 'n': cid = 2; break;            // ㄴ
    case 'd': cid = 3; break;            // ㄷ
    case 'r': case 'l': cid = 5; break;  // ㄹ
    case 'm': cid = 6; break;            // ㅁ
    case 'b': cid = 7; break;            // ㅂ
    case 's': cid = 9; break;            // ㅅ
    case 'x': cid = 11; break;           // ㅇ (standalone / initial / jongseong)
    case 'j': cid = 12; break;           // ㅈ
    case 'c': cid = 14; break;           // ㅊ (wait for ch)
    case 't': cid = 16; break;           // ㅌ
    case 'p': cid = 17; break;           // ㅍ
    case 'h': cid = 18; break;           // ㅎ
  }
  if (cid >= 0) {
    gj_ime_input_jamo(0, cid);
    g_rom_buf[0] = (char)ch;
    g_rom_len = 1;
    return 1;
  }
  return 0;
}

static void gj_ime_set_mode(uint8_t m) {
  if (m > 4) m = 0;
  gj_ime_commit();
  g_gj_ime_mode = m;
  if (m >= 1 && m <= 4) g_gj_ime_pref = m;
}

static uint8_t gj_ime_get_mode(void) {
  return g_gj_ime_mode;
}

static uint8_t g_utf8_buf[3];
static uint8_t g_utf8_len = 0;

static void gj_ime_flush_utf8(void) {
  for (uint8_t i = 0; i < g_utf8_len; i++) {
    gj_ime_raw_push(g_utf8_buf[i]);
  }
  g_utf8_len = 0;
}

static int gj_ime_handle_utf8_hangul(uint16_t u16) {
  static const uint16_t kChoCompat[19] = {
    0x3131,0x3132,0x3134,0x3137,0x3138,0x3139,0x3141,0x3142,0x3143,
    0x3145,0x3146,0x3147,0x3148,0x3149,0x314A,0x314B,0x314C,0x314D,0x314E
  };
  if (u16 >= 0x3131 && u16 <= 0x314E) {
    for (int i = 0; i < 19; i++) {
      if (kChoCompat[i] == u16) {
        gj_ime_input_jamo(0, i);
        return 1;
      }
    }
    return 0;
  }
  if (u16 >= 0x314F && u16 <= 0x3163) {
    gj_ime_input_jamo(1, (int)(u16 - 0x314F));
    return 1;
  }
  if (u16 >= 0xAC00 && u16 <= 0xD7A3) {
    uint16_t idx = (uint16_t)(u16 - 0xAC00);
    gj_ime_commit();
    g_ime_cho = (int8_t)(idx / (21 * 28));
    g_ime_jung = (int8_t)((idx / 28) % 21);
    g_ime_jong = (int8_t)(idx % 28);
    gj_ime_push_utf16(u16);
    g_ime_has_char = 1;
    return 1;
  }
  return 0;
}

static void gj_ime_feed_ex(unsigned char ch, int web_std) {
  if (web_std) {
    if (g_utf8_len == 0 && ch >= 0xE0 && ch <= 0xEF) {
      g_utf8_buf[0] = ch;
      g_utf8_len = 1;
      return;
    }
    if (g_utf8_len > 0) {
      if ((ch & 0xC0) == 0x80) {
        g_utf8_buf[g_utf8_len++] = ch;
        if (g_utf8_len == 3) {
          uint16_t u16 = (uint16_t)(((uint16_t)(g_utf8_buf[0] & 0x0F) << 12) |
                                    ((uint16_t)(g_utf8_buf[1] & 0x3F) << 6) |
                                    (uint16_t)(g_utf8_buf[2] & 0x3F));
          g_utf8_len = 0;
          if (gj_ime_handle_utf8_hangul(u16)) return;
          gj_ime_commit();
          gj_ime_push_utf16(u16);
          return;
        }
        return;
      }
      gj_ime_flush_utf8();
    }
  }

  if (ch == 0x0B || ch == '\t') { // Ctrl+K or Tab toggles ASCII <-> preferred Hangul mode
    gj_ime_set_mode((g_gj_ime_mode == 0) ? g_gj_ime_pref : 0);
    return;
  }
  if (ch == '\b' || ch == 0x7F) {
    if (gj_ime_backspace()) return;
    gj_ime_raw_push(ch);
    return;
  }
  if (g_gj_ime_mode == 0) {
    gj_ime_commit();
    gj_ime_raw_push(ch);
    return;
  }
  if (g_gj_ime_mode == 1 && gj_ime_handle_romaja(ch, 0)) return;
  if (g_gj_ime_mode == 2 && gj_ime_handle_2beol(ch, web_std ? 0 : 1)) return;
  if (g_gj_ime_mode == 3 && gj_ime_handle_2beol(ch, 0)) return;
  if (g_gj_ime_mode == 4 && gj_ime_handle_romaja(ch, web_std ? 0 : 1)) return;

  gj_ime_commit();
  gj_ime_raw_push(ch);
}

static void gj_ime_feed(unsigned char ch) {
  gj_ime_feed_ex(ch, 0);
}

#endif // __GJ_HANGUL_IME_H__

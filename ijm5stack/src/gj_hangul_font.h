#ifndef __GJ_HANGUL_FONT_H__
#define __GJ_HANGUL_FONT_H__

#include <stdint.h>
#include <string.h>

// 16x16 Hangul syllable & jamo bitmap synthesizer (16 rows of uint16_t, MSB = left)

static inline void gj_hf_pset(uint16_t rows[16], int x, int y) {
  if ((unsigned)x < 16 && (unsigned)y < 16) {
    rows[y] |= (uint16_t)(0x8000u >> x);
  }
}

static inline void gj_hf_hline(uint16_t rows[16], int x0, int x1, int y) {
  if ((unsigned)y >= 16) return;
  if (x0 > x1) { int t = x0; x0 = x1; x1 = t; }
  for (int x = x0; x <= x1; x++) gj_hf_pset(rows, x, y);
}

static inline void gj_hf_vline(uint16_t rows[16], int x, int y0, int y1) {
  if ((unsigned)x >= 16) return;
  if (y0 > y1) { int t = y0; y0 = y1; y1 = t; }
  for (int y = y0; y <= y1; y++) gj_hf_pset(rows, x, y);
}

static inline void gj_hf_rect(uint16_t rows[16], int x, int y, int w, int h) {
  if (w < 2 || h < 2) {
    for (int j = 0; j < h; j++) gj_hf_hline(rows, x, x + w - 1, y + j);
    return;
  }
  gj_hf_hline(rows, x, x + w - 1, y);
  gj_hf_hline(rows, x, x + w - 1, y + h - 1);
  gj_hf_vline(rows, x, y, y + h - 1);
  gj_hf_vline(rows, x + w - 1, y, y + h - 1);
}

static inline void gj_hf_diag_l(uint16_t rows[16], int x0, int y0, int x1, int y1) {
  int steps = (y1 > y0) ? (y1 - y0) : (y0 - y1);
  int dx = (x1 > x0) ? (x1 - x0) : (x0 - x1);
  if (dx > steps) steps = dx;
  if (steps <= 0) { gj_hf_pset(rows, x0, y0); return; }
  for (int i = 0; i <= steps; i++) {
    int x = x0 + ((x1 - x0) * i) / steps;
    int y = y0 + ((y1 - y0) * i) / steps;
    gj_hf_pset(rows, x, y);
  }
}

// Draw single consonant by index (0..18 Choseong order):
// 0:ㄱ 1:ㄲ 2:ㄴ 3:ㄷ 4:ㄸ 5:ㄹ 6:ㅁ 7:ㅂ 8:ㅃ 9:ㅅ 10:ㅆ 11:ㅇ 12:ㅈ 13:ㅉ 14:ㅊ 15:ㅋ 16:ㅌ 17:ㅍ 18:ㅎ
static void gj_hf_draw_cons(uint16_t rows[16], int cid, int x, int y, int w, int h) {
  if (w < 3) w = 3;
  if (h < 3) h = 3;
  int x1 = x + w - 1;
  int y1 = y + h - 1;
  int mx = x + w / 2;
  int my = y + h / 2;

  switch (cid) {
    case 0: // ㄱ
      gj_hf_hline(rows, x, x1, y);
      gj_hf_vline(rows, x1, y, y1);
      break;
    case 1: { // ㄲ
      int hw = (w - 1) / 2;
      if (hw < 2) hw = 2;
      gj_hf_draw_cons(rows, 0, x, y, hw, h);
      gj_hf_draw_cons(rows, 0, x1 - hw + 1, y, hw, h);
      break;
    }
    case 2: // ㄴ
      gj_hf_vline(rows, x, y, y1);
      gj_hf_hline(rows, x, x1, y1);
      break;
    case 3: // ㄷ
      gj_hf_hline(rows, x, x1, y);
      gj_hf_vline(rows, x, y, y1);
      gj_hf_hline(rows, x, x1, y1);
      break;
    case 4: { // ㄸ
      int hw = (w - 1) / 2;
      if (hw < 2) hw = 2;
      gj_hf_draw_cons(rows, 3, x, y, hw, h);
      gj_hf_draw_cons(rows, 3, x1 - hw + 1, y, hw, h);
      break;
    }
    case 5: // ㄹ
      gj_hf_hline(rows, x, x1, y);
      gj_hf_vline(rows, x1, y, my);
      gj_hf_hline(rows, x, x1, my);
      gj_hf_vline(rows, x, my, y1);
      gj_hf_hline(rows, x, x1, y1);
      break;
    case 6: // ㅁ
      gj_hf_rect(rows, x, y, w, h);
      break;
    case 7: // ㅂ
      gj_hf_vline(rows, x, y, y1);
      gj_hf_vline(rows, x1, y, y1);
      gj_hf_hline(rows, x, x1, my);
      gj_hf_hline(rows, x, x1, y1);
      break;
    case 8: { // ㅃ
      int hw = (w - 1) / 2;
      if (hw < 2) hw = 2;
      gj_hf_draw_cons(rows, 7, x, y, hw, h);
      gj_hf_draw_cons(rows, 7, x1 - hw + 1, y, hw, h);
      break;
    }
    case 9: // ㅅ
      gj_hf_diag_l(rows, mx, y, x, y1);
      gj_hf_diag_l(rows, mx, y, x1, y1);
      break;
    case 10: { // ㅆ
      int hw = (w - 1) / 2;
      if (hw < 2) hw = 2;
      gj_hf_draw_cons(rows, 9, x, y, hw, h);
      gj_hf_draw_cons(rows, 9, x1 - hw + 1, y, hw, h);
      break;
    }
    case 11: // ㅇ
      if (w >= 5 && h >= 5) {
        gj_hf_hline(rows, x + 1, x1 - 1, y);
        gj_hf_hline(rows, x + 1, x1 - 1, y1);
        gj_hf_vline(rows, x, y + 1, y1 - 1);
        gj_hf_vline(rows, x1, y + 1, y1 - 1);
      } else {
        gj_hf_rect(rows, x, y, w, h);
      }
      break;
    case 12: // ㅈ
      gj_hf_hline(rows, x, x1, y);
      gj_hf_diag_l(rows, mx, y, x, y1);
      gj_hf_diag_l(rows, mx, y, x1, y1);
      break;
    case 13: { // ㅉ
      int hw = (w - 1) / 2;
      if (hw < 2) hw = 2;
      gj_hf_draw_cons(rows, 12, x, y, hw, h);
      gj_hf_draw_cons(rows, 12, x1 - hw + 1, y, hw, h);
      break;
    }
    case 14: { // ㅊ
      int top_y = (h >= 6) ? (y + 2) : (y + 1);
      gj_hf_vline(rows, mx, y, top_y - 1);
      gj_hf_hline(rows, x, x1, top_y);
      gj_hf_diag_l(rows, mx, top_y, x, y1);
      gj_hf_diag_l(rows, mx, top_y, x1, y1);
      break;
    }
    case 15: // ㅋ
      gj_hf_hline(rows, x, x1, y);
      gj_hf_vline(rows, x1, y, y1);
      gj_hf_hline(rows, x, x1, my);
      break;
    case 16: // ㅌ
      gj_hf_hline(rows, x, x1, y);
      gj_hf_hline(rows, x, x1, my);
      gj_hf_hline(rows, x, x1, y1);
      gj_hf_vline(rows, x, y, y1);
      break;
    case 17: // ㅍ
      gj_hf_hline(rows, x, x1, y);
      gj_hf_hline(rows, x, x1, y1);
      gj_hf_vline(rows, x + w / 4, y, y1);
      gj_hf_vline(rows, x1 - w / 4, y, y1);
      break;
    case 18: { // ㅎ
      int bar_y = (h >= 6) ? (y + 2) : (y + 1);
      gj_hf_vline(rows, mx, y, bar_y - 1);
      gj_hf_hline(rows, x, x1, bar_y);
      int cy = bar_y + 2;
      int ch = y1 - cy + 1;
      if (ch < 3) { cy = bar_y + 1; ch = y1 - cy + 1; }
      int cw = (w >= 6) ? (w - 2) : w;
      int cx = x + (w - cw) / 2;
      gj_hf_draw_cons(rows, 11, cx, cy, cw, ch);
      break;
    }
  }
}

// Draw Jongseong (1..27) in bottom box
static void gj_hf_draw_jong(uint16_t rows[16], int jid, int x, int y, int w, int h) {
  static const int8_t kSingleMap[28] = {
    -1, 0, 1, -1, 2, -1, -1, 3, 5, -1, -1, -1, -1, -1, -1, -1,
    6, 7, -1, 9, 10, 11, 12, 14, 15, 16, 17, 18
  };
  static const int8_t kPairMap[28][2] = {
    {-1,-1},{-1,-1},{-1,-1},{0,9},{-1,-1},{2,12},{2,18},{-1,-1},
    {-1,-1},{5,0},{5,6},{5,7},{5,9},{5,16},{5,17},{5,18},
    {-1,-1},{-1,-1},{7,9},{-1,-1},{-1,-1},{-1,-1},{-1,-1},{-1,-1},
    {-1,-1},{-1,-1},{-1,-1},{-1,-1}
  };
  if (jid <= 0 || jid >= 28) return;
  if (kSingleMap[jid] >= 0) {
    gj_hf_draw_cons(rows, kSingleMap[jid], x, y, w, h);
  } else if (kPairMap[jid][0] >= 0) {
    int hw = (w - 1) / 2;
    gj_hf_draw_cons(rows, kPairMap[jid][0], x, y, hw, h);
    gj_hf_draw_cons(rows, kPairMap[jid][1], x + w - hw, y, hw, h);
  }
}

// Draw Jungseong (0..20)
// Right-vertical: 0:ㅏ 1:ㅐ 2:ㅑ 3:ㅒ 4:ㅓ 5:ㅔ 6:ㅕ 7:ㅖ 20:ㅣ
// Bottom-horiz:   8:ㅗ 12:ㅛ 13:ㅜ 17:ㅠ 18:ㅡ
// Compound:       9:ㅘ 10:ㅙ 11:ㅚ 14:ㅝ 15:ㅞ 16:ㅟ 19:ㅢ
static void gj_hf_draw_jung(uint16_t rows[16], int vid, int has_jong, int x_max, int y_max) {
  int vx = x_max - 2; // vertical stem x
  int vy0 = 1;
  int vy1 = has_jong ? (y_max - 6) : y_max;
  int vmid = (vy0 + vy1) / 2;

  auto draw_vert_right = [&](int stem_x, int tick_dir, int double_tick, int extra_bar) {
    gj_hf_vline(rows, stem_x, vy0, vy1);
    if (tick_dir > 0) {
      if (!double_tick) gj_hf_hline(rows, stem_x, stem_x + 2, vmid);
      else {
        gj_hf_hline(rows, stem_x, stem_x + 2, vmid - 2);
        gj_hf_hline(rows, stem_x, stem_x + 2, vmid + 2);
      }
    } else if (tick_dir < 0) {
      if (!double_tick) gj_hf_hline(rows, stem_x - 2, stem_x, vmid);
      else {
        gj_hf_hline(rows, stem_x - 2, stem_x, vmid - 2);
        gj_hf_hline(rows, stem_x - 2, stem_x, vmid + 2);
      }
    }
    if (extra_bar) {
      gj_hf_vline(rows, x_max, vy0, vy1);
    }
  };

  int hy = has_jong ? 8 : 11;
  int hx0 = 1, hx1 = x_max;
  int hmid = (hx0 + hx1) / 2;

  auto draw_horiz_bot = [&](int y_bar, int tick_dir, int double_tick) {
    gj_hf_hline(rows, hx0, hx1, y_bar);
    if (tick_dir < 0) { // up (ㅗ/ㅛ)
      if (!double_tick) gj_hf_vline(rows, hmid, y_bar - 2, y_bar);
      else {
        gj_hf_vline(rows, hmid - 2, y_bar - 2, y_bar);
        gj_hf_vline(rows, hmid + 2, y_bar - 2, y_bar);
      }
    } else if (tick_dir > 0) { // down (ㅜ/ㅠ)
      if (!double_tick) gj_hf_vline(rows, hmid, y_bar, y_bar + 2);
      else {
        gj_hf_vline(rows, hmid - 2, y_bar, y_bar + 2);
        gj_hf_vline(rows, hmid + 2, y_bar, y_bar + 2);
      }
    }
  };

  switch (vid) {
    case 0:  draw_vert_right(vx, +1, 0, 0); break; // ㅏ
    case 1:  draw_vert_right(vx - 2, +1, 0, 1); break; // ㅐ
    case 2:  draw_vert_right(vx, +1, 1, 0); break; // ㅑ
    case 3:  draw_vert_right(vx - 2, +1, 1, 1); break; // ㅒ
    case 4:  draw_vert_right(vx + 1, -1, 0, 0); break; // ㅓ
    case 5:  draw_vert_right(vx - 1, -1, 0, 1); break; // ㅔ
    case 6:  draw_vert_right(vx + 1, -1, 1, 0); break; // ㅕ
    case 7:  draw_vert_right(vx - 1, -1, 1, 1); break; // ㅖ
    case 20: draw_vert_right(vx + 1,  0, 0, 0); break; // ㅣ

    case 8:  draw_horiz_bot(hy, -1, 0); break; // ㅗ
    case 12: draw_horiz_bot(hy, -1, 1); break; // ㅛ
    case 13: draw_horiz_bot(hy - 1, +1, 0); break; // ㅜ
    case 17: draw_horiz_bot(hy - 1, +1, 1); break; // ㅠ
    case 18: draw_horiz_bot(hy, 0, 0); break; // ㅡ

    case 9:  hx1 = vx - 1; hmid = (hx0 + hx1) / 2; draw_horiz_bot(hy, -1, 0); draw_vert_right(vx, +1, 0, 0); break; // ㅘ
    case 10: hx1 = vx - 3; hmid = (hx0 + hx1) / 2; draw_horiz_bot(hy, -1, 0); draw_vert_right(vx - 2, +1, 0, 1); break; // ㅙ
    case 11: hx1 = vx - 1; hmid = (hx0 + hx1) / 2; draw_horiz_bot(hy, -1, 0); draw_vert_right(vx + 1, 0, 0, 0); break; // ㅚ
    case 14: hx1 = vx - 1; hmid = (hx0 + hx1) / 2; draw_horiz_bot(hy - 1, +1, 0); draw_vert_right(vx + 1, -1, 0, 0); break; // ㅝ
    case 15: hx1 = vx - 3; hmid = (hx0 + hx1) / 2; draw_horiz_bot(hy - 1, +1, 0); draw_vert_right(vx - 1, -1, 0, 1); break; // ㅞ
    case 16: hx1 = vx - 1; hmid = (hx0 + hx1) / 2; draw_horiz_bot(hy - 1, +1, 0); draw_vert_right(vx + 1, 0, 0, 0); break; // ㅟ
    case 19: hx1 = vx - 1; hmid = (hx0 + hx1) / 2; draw_horiz_bot(hy, 0, 0); draw_vert_right(vx + 1, 0, 0, 0); break; // ㅢ
  }
}

static inline int gj_hf_is_hangul_code(uint16_t code) {
  return (code >= 0xAC00 && code <= 0xD7A3) || (code >= 0x3131 && code <= 0x3163);
}

static void gj_hf_render_16x16(uint16_t code, uint16_t rows[16]) {
  memset(rows, 0, sizeof(uint16_t) * 16);

  // Compatibility Jamo U+3131..U+3163
  if (code >= 0x3131 && code <= 0x314E) {
    static const int8_t kCompatCons[30] = {
      0, 1, -1, 2, -1, -1, 3, 4, 5, -1, -1, -1, -1, -1, -1, -1,
      6, 7, 8, -1, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18
    };
    int idx = code - 0x3131;
    if (kCompatCons[idx] >= 0) {
      gj_hf_draw_cons(rows, kCompatCons[idx], 2, 2, 12, 12);
    } else {
      // Compound jongseong compat jamo (ㄳ, ㄵ, ㄶ, ㄺ, ㄻ, ㄼ, ㄽ, ㄾ, ㄿ, ㅀ, ㅄ)
      static const int8_t kPair[30][2] = {
        {-1,-1},{-1,-1},{0,9},{-1,-1},{2,12},{2,18},{-1,-1},{-1,-1},{-1,-1},{5,0},
        {5,6},{5,7},{5,9},{5,16},{5,17},{5,18},{-1,-1},{-1,-1},{-1,-1},{7,9}
      };
      if (idx < 20 && kPair[idx][0] >= 0) {
        gj_hf_draw_cons(rows, kPair[idx][0], 1, 2, 6, 12);
        gj_hf_draw_cons(rows, kPair[idx][1], 9, 2, 6, 12);
      }
    }
    return;
  }
  if (code >= 0x314F && code <= 0x3163) {
    int vid = code - 0x314F;
    gj_hf_draw_jung(rows, vid, 0, 11, 14);
    return;
  }

  if (code < 0xAC00 || code > 0xD7A3) return;
  int s = code - 0xAC00;
  int cho = s / (21 * 28);
  int jung = (s / 28) % 21;
  int jong = s % 28;
  int has_jong = (jong > 0) ? 1 : 0;

  // Classify vowel placement: 0=right-vertical, 1=bottom-horiz, 2=compound
  int vtype = 2;
  if (jung <= 7 || jung == 20) vtype = 0;
  else if (jung == 8 || jung == 12 || jung == 13 || jung == 17 || jung == 18) vtype = 1;

  int ch_h = has_jong ? 7 : 11;
  if (vtype == 0) {
    // Left side Choseong
    gj_hf_draw_cons(rows, cho, 1, 2, 7, ch_h);
  } else if (vtype == 1) {
    // Top side Choseong
    int ch_h1 = has_jong ? 5 : 8;
    gj_hf_draw_cons(rows, cho, 2, 1, 12, ch_h1);
  } else {
    // Top-left Choseong
    int ch_h2 = has_jong ? 5 : 7;
    gj_hf_draw_cons(rows, cho, 1, 1, 7, ch_h2);
  }

  gj_hf_draw_jung(rows, jung, has_jong, 14, 14);

  if (has_jong) {
    gj_hf_draw_jong(rows, jong, 2, 11, 12, 4);
  }
}

static inline void gj_hf_render_16x16_ex(uint16_t code, uint16_t rows16[16], int use_8x8) {
  gj_hf_render_16x16(code, rows16);
  if (!use_8x8) return;
  for (int r = 0; r < 8; r++) {
    uint16_t src = rows16[r * 2] | rows16[r * 2 + 1];
    uint16_t w = 0;
    for (int c = 0; c < 8; c++) {
      if (src & (0xC000u >> (c * 2))) w |= (uint16_t)(0xC000u >> (c * 2));
    }
    rows16[r * 2] = w;
    rows16[r * 2 + 1] = w;
  }
}

#endif // __GJ_HANGUL_FONT_H__

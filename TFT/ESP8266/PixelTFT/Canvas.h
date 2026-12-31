#pragma once
#include <stdint.h>
// All coordinates are logical landscape pixels. A canvas owns no storage.
namespace px {
using C = uint16_t;
constexpr C rgb(unsigned c) { return ((c >> 8) & 0xf800) | ((c >> 5) & 0x7e0) | ((c >> 3) & 31); }
constexpr C ink = rgb(0x080d20), slate = rgb(0x172440), fog = rgb(0x97b2cd), white = rgb(0xf4faff),
            ice = rgb(0x52f6e2), pink = rgb(0xff526c), gold = rgb(0xffcf50), lime = rgb(0xadf262),
            violet = rgb(0xb392ff);
inline int lo(int a, int b) { return a < b ? a : b; }
inline int hi(int a, int b) { return a > b ? a : b; }
inline int cap(int v, int a, int b) { return lo(b, hi(v, a)); }
inline int mag(int a) { return a < 0 ? -a : a; }
inline int sign(int a) { return (a > 0) - (a < 0); }
inline int wave(int v, int n) {
  int a = (v & 255);
  return (64 - mag(128 - a)) * n / 64;
}
inline unsigned hash(unsigned v) {
  v ^= v >> 16;
  v *= 0x7feb352du;
  v ^= v >> 15;
  v *= 0x846ca68bu;
  return v ^ (v >> 16);
}
inline C mix(C a, C b, int f) {
  unsigned t = cap(f, 0, 32);
  return ((((a & 0xf81f) * (32 - t) + (b & 0xf81f) * t) >> 5) & 0xf81f) |
         ((((a & 2016) * (32 - t) + (b & 2016) * t) >> 5) & 2016);
}
// Five-bit scan lines. Original block lettering at 1x, 2x or 3x.
static const uint8_t face[][7] = {
    {14, 17, 19, 21, 25, 17, 14}, {4, 12, 4, 4, 4, 4, 14},      {30, 1, 1, 14, 16, 16, 31},
    {30, 1, 1, 14, 1, 1, 30},     {2, 6, 10, 18, 31, 2, 2},     {31, 16, 16, 30, 1, 1, 30},
    {14, 16, 16, 30, 17, 17, 14}, {31, 1, 2, 4, 8, 8, 8},       {14, 17, 17, 14, 17, 17, 14},
    {14, 17, 17, 15, 1, 1, 14},   {14, 17, 17, 31, 17, 17, 17}, {30, 17, 17, 30, 17, 17, 30},
    {15, 16, 16, 16, 16, 16, 15}, {30, 17, 17, 17, 17, 17, 30}, {31, 16, 16, 30, 16, 16, 31},
    {31, 16, 16, 30, 16, 16, 16}, {15, 16, 16, 23, 17, 17, 15}, {17, 17, 17, 31, 17, 17, 17},
    {14, 4, 4, 4, 4, 4, 14},      {7, 2, 2, 2, 2, 18, 12},      {17, 18, 20, 24, 20, 18, 17},
    {16, 16, 16, 16, 16, 16, 31}, {17, 27, 21, 21, 17, 17, 17}, {17, 25, 25, 21, 19, 19, 17},
    {14, 17, 17, 17, 17, 17, 14}, {30, 17, 17, 30, 16, 16, 16}, {14, 17, 17, 17, 21, 18, 13},
    {30, 17, 17, 30, 20, 18, 17}, {15, 16, 16, 14, 1, 1, 30},   {31, 4, 4, 4, 4, 4, 4},
    {17, 17, 17, 17, 17, 17, 14}, {17, 17, 17, 17, 17, 10, 4},  {17, 17, 17, 21, 21, 27, 17},
    {17, 17, 10, 4, 10, 17, 17},  {17, 17, 10, 4, 4, 4, 4},     {31, 1, 2, 4, 8, 16, 31},
    {0, 4, 4, 31, 4, 4, 0},       {0, 0, 0, 14, 0, 0, 0},       {1, 1, 2, 4, 8, 16, 16},
    {0, 4, 0, 0, 0, 4, 0},        {0, 0, 0, 0, 0, 0, 4},        {2, 4, 8, 16, 8, 4, 2},
    {8, 4, 2, 1, 2, 4, 8},        {0, 0, 0, 0, 0, 0, 0}};
struct Canvas {
  C *p;
  int top, end;
  bool hits(int y, int h = 1) const { return y < end && y + h > top; }
  void dot(int x, int y, C c) {
    if (unsigned(x) < 320 && hits(y))
      p[(y - top) * 320 + x] = c;
  }
  void box(int x, int y, int w, int h, C c) {
    int l = hi(x, 0), r = lo(x + w, 320), a = hi(top, y), b = lo(end, y + h);
    if (l >= r || a >= b)
      return;
    for (int j = a; j < b; j++) {
      C *d = p + (j - top) * 320 + l;
      for (int k = l; k < r; k++)
        *d++ = c;
    }
  }
  void panel(int x, int y, int w, int h, C c) {
    box(x + 3, y, w - 6, h, c);
    box(x + 1, y + 1, w - 2, h - 2, c);
    box(x, y + 3, w, h - 6, c);
  }
  void line(int x, int y, int u, int v, C c) {
    if (hi(y, v) < top || lo(y, v) >= end)
      return;
    int dx = mag(u - x), dy = -mag(v - y), sx = sign(u - x), sy = sign(v - y), e = dx + dy;
    for (;;) {
      dot(x, y, c);
      if (x == u && y == v)
        break;
      int k = e * 2;
      if (k >= dy) {
        e += dy;
        x += sx;
      }
      if (k <= dx) {
        e += dx;
        y += sy;
      }
    }
  }
  void disc(int x, int y, int r, C c) {
    if (!hits(y - r, r * 2 + 1))
      return;
    int z = r;
    for (int i = 0; i <= r; i++) {
      while (i * i + z * z > r * r)
        z--;
      box(x - z, y + i, 2 * z + 1, 1, c);
      if (i)
        box(x - z, y - i, 2 * z + 1, 1, c);
    }
  }
  void grad(int y, int h, C a, C b) {
    for (int j = hi(y, top); j < lo(y + h, end); j++)
      box(0, j, 320, 1, mix(a, b, (j - y) * 32 / h));
  }
  void star(int x, int y, int s, C c) {
    box(x - s, y, s * 2 + 1, 1, c);
    box(x, y - s, 1, s * 2 + 1, c);
    dot(x, y, white);
  }
  static int width(const char *s, int k = 1) {
    int n = 0;
    while (*s++)
      n += 6 * k;
    return n ? n - k : 0;
  }
  void text(int x, int y, const char *s, C c, int k = 1) {
    if (!hits(y, k * 7))
      return;
    while (*s) {
      char a = *s++;
      int i = a >= 'A' && a <= 'Z'   ? a - 'A' + 10
              : a >= '0' && a <= '9' ? a - '0'
              : a == '+'             ? 36
              : a == '-'             ? 37
              : a == '/'             ? 38
              : a == ':'             ? 39
              : a == '.'             ? 40
              : a == '<'             ? 41
              : a == '>'             ? 42
                                     : 43;
      for (int j = 0; j < 7; j++)
        if (hits(y + j * k, k))
          for (int b = 0; b < 5; b++)
            if (face[i][j] & (16 >> b))
              box(x + b * k, y + j * k, k, k, c);
      x += 6 * k;
    }
  }
  void center(int x, int y, const char *s, C c, int k = 1) {
    text(x - width(s, k) / 2, y, s, c, k);
  }
  void num(int x, int y, int v, C c, int k = 1, int digits = 1) {
    char s[12] = {};
    int n = 11;
    v = hi(0, v);
    do {
      s[--n] = '0' + v % 10;
      v /= 10;
    } while (n > 0 && (v || 11 - n < digits));
    text(x, y, s + n, c, k);
  }
  void bar(int x, int y, int w, int h, int value, int total, C c) {
    box(x, y, w, h, slate);
    box(x, y, w * cap(value, 0, total) / total, h, c);
  }
};
} // namespace px

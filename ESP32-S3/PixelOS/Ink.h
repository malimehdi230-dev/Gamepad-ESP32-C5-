#pragma once
#include <stdint.h>
namespace px {
using Byte = uint8_t;
inline int low(int a, int b) { return a < b ? a : b; }
inline int high(int a, int b) { return a > b ? a : b; }
inline int clampi(int a, int lo, int hi) { return low(hi, high(lo, a)); }
inline int mag(int a) { return a < 0 ? -a : a; }
inline int signum(int a) { return (a > 0) - (a < 0); }
inline int wave(int tick, int half) { return half - mag(tick % (2 * half) - half); }
uint32_t seed = 404;
int dice(int n) {
  seed ^= seed << 13;
  seed ^= seed >> 17;
  seed ^= seed << 5;
  return int(seed % uint32_t(n));
}
// Page-packed monochrome bitmap. Same bytes drive the physical OLED and the simulator.
Byte fb[1024];
void clear() {
  for (auto &b : fb)
    b = 0;
}
void dot(int x, int y, int ink = 1) {
  if (unsigned(x) >= 128 || unsigned(y) >= 64)
    return;
  Byte &v = fb[(y >> 3) * 128 + x];
  Byte bit = 1 << (y & 7);
  if (ink)
    v |= bit;
  else
    v &= ~bit;
}
void box(int x, int y, int w, int h, int ink = 1) {
  for (int j = high(0, y); j < low(y + h, 64); j++)
    for (int i = high(0, x); i < low(x + w, 128); i++)
      dot(i, j, ink);
}
void frame(int x, int y, int w, int h, int ink = 1) {
  box(x, y, w, 1, ink);
  box(x, y + h - 1, w, 1, ink);
  box(x, y, 1, h, ink);
  box(x + w - 1, y, 1, h, ink);
}
void line(int x, int y, int a, int b, int ink = 1) {
  int dx = mag(a - x), dy = -mag(b - y), sx = signum(a - x), sy = signum(b - y), e = dx + dy;
  while (true) {
    dot(x, y, ink);
    if (x == a && y == b)
      break;
    int t = 2 * e;
    if (t >= dy) {
      e += dy;
      x += sx;
    }
    if (t <= dx) {
      e += dx;
      y += sy;
    }
  }
}
void ring(int cx, int cy, int r) {
  int x = r, y = 0, p = 1 - r;
  while (x >= y) {
    for (int i = -1; i <= 1; i += 2)
      for (int j = -1; j <= 1; j += 2) {
        dot(cx + i * x, cy + j * y);
        dot(cx + i * y, cy + j * x);
      }
    y++;
    if (p < 0)
      p += 2 * y + 1;
    else {
      x--;
      p += 2 * (y - x) + 1;
    }
  }
}
// Five-column bitmap face. Lowercase letters used by the signature have their own glyphs.
const char keys[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ.-+:/<>!?@he ngir*[]=";
const Byte font[][5] = {
    {62, 81, 73, 69, 62},   {0, 66, 127, 64, 0},   {98, 81, 73, 73, 70},     {34, 65, 73, 73, 54},
    {24, 20, 18, 127, 16},  {39, 69, 69, 69, 57},  {62, 73, 73, 73, 50},     {1, 113, 9, 5, 3},
    {54, 73, 73, 73, 54},   {38, 73, 73, 73, 62},  {126, 9, 9, 9, 126},      {127, 73, 73, 73, 54},
    {62, 65, 65, 65, 34},   {127, 65, 65, 34, 28}, {127, 73, 73, 73, 65},    {127, 9, 9, 9, 1},
    {62, 65, 73, 73, 122},  {127, 8, 8, 8, 127},   {65, 65, 127, 65, 65},    {32, 64, 65, 63, 1},
    {127, 8, 20, 34, 65},   {127, 64, 64, 64, 64}, {127, 2, 12, 2, 127},     {127, 4, 8, 16, 127},
    {62, 65, 65, 65, 62},   {127, 9, 9, 9, 6},     {62, 65, 81, 33, 94},     {127, 9, 25, 41, 70},
    {38, 73, 73, 73, 50},   {1, 1, 127, 1, 1},     {63, 64, 64, 64, 63},     {31, 32, 64, 32, 31},
    {127, 32, 24, 32, 127}, {99, 20, 8, 20, 99},   {7, 8, 112, 8, 7},        {97, 81, 73, 69, 67},
    {0, 96, 96, 0, 0},      {8, 8, 8, 8, 8},       {8, 8, 62, 8, 8},         {0, 54, 54, 0, 0},
    {96, 16, 8, 4, 3},      {8, 20, 34, 65, 0},    {0, 65, 34, 20, 8},       {0, 0, 95, 0, 0},
    {2, 1, 89, 9, 6},       {62, 65, 93, 85, 94},  {127, 4, 4, 4, 120},      {56, 84, 84, 84, 24},
    {0, 0, 0, 0, 0},        {124, 8, 4, 4, 120},   {24, 164, 164, 164, 124}, {0, 68, 125, 64, 0},
    {124, 8, 4, 4, 8},      {20, 8, 62, 8, 20},    {0, 127, 65, 65, 0},      {0, 65, 65, 127, 0},
    {20, 20, 20, 20, 20}};
static_assert(sizeof(keys) - 1 == sizeof(font) / 5, "glyphs");
int span(const char *s) {
  int n = 0;
  while (*s++)
    n++;
  return n * 6 - 1;
}
void text(int x, int y, const char *s, int ink = 1, int z = 1) {
  for (; *s; s++, x += 6 * z) {
    int k = 0;
    while (keys[k] && keys[k] != *s)
      k++;
    if (keys[k])
      for (int i = 0; i < 5; i++)
        for (int j = 0; j < 8; j++)
          if (font[k][i] & (1 << j))
            box(x + i * z, y + j * z, z, z, ink);
  }
}
void mid(int y, const char *s, int z = 1, int ink = 1) { text(64 - span(s) * z / 2, y, s, ink, z); }
void num(int x, int y, int n, int z = 1, int ink = 1, int pad = 0) {
  char buf[14] = {};
  int i = 12;
  bool neg = n < 0;
  if (neg)
    n = -n;
  do {
    buf[i--] = char(48 + n % 10);
    n /= 10;
  } while (n || 12 - i < pad);
  if (neg)
    buf[i--] = '-';
  text(x, y, buf + i + 1, ink, z);
}
// Original little glyphs, row-major. 0..9 cartridges, 10..13 system, 14..16 expansion.
const Byte glyphs[][8] = {{0x72, 0x52, 0x5e, 0x40, 0x7e, 0x03, 0x1b, 0x1e},
                          {0x18, 0x3c, 0x24, 0x7e, 0x5a, 0xdb, 0x99, 0x24},
                          {0x3c, 0x66, 0x42, 0xff, 0xdb, 0xff, 0x42, 0x42},
                          {0x81, 0x81, 0x09, 0x18, 0x10, 0x80, 0x81, 0x81},
                          {0xdb, 0xdb, 0x6d, 0, 8, 0, 0x7e, 0},
                          {0x24, 0x7e, 0xff, 0x99, 0xff, 0x3c, 0x24, 0x66},
                          {0x0, 0x0e, 0x3b, 0xf9, 0xbf, 0x7c, 0x30, 0},
                          {0x1e, 0x1b, 0x18, 0x3e, 0x78, 0xbf, 0x24, 0x46},
                          {0xff, 0x81, 0xbd, 0xa5, 0xa1, 0xaf, 0x80, 0xfe},
                          {0x81, 0xc3, 0x7e, 0xa5, 0xff, 0x5a, 0x42, 0x24},
                          {0x18, 0x18, 0x7e, 0x18, 0x18, 0x7e, 0xff, 0x81},
                          {0x00, 0x66, 0xff, 0xb5, 0x1b, 0xb7, 0xc3, 0},
                          {8, 42, 43, 107, 235, 127, 62, 28},
                          {0x18, 0x5a, 0x7e, 0xe7, 0xe7, 0x7e, 0x5a, 0x18},
                          {0x1c, 0, 0x38, 0, 0x3c, 0, 0x7e, 0x7e},
                          {0x42, 0x5a, 0x42, 0xe7, 0xa5, 0xe7, 0x42, 0x5a},
                          {0x18, 0x3c, 0x18, 0xe7, 0xe7, 0x18, 0x3c, 0x18}};
void sprite(int x, int y, int id, int s = 1, int ink = 1) {
  for (int i = 0; i < 8; i++)
    for (int j = 0; j < 8; j++)
      if (glyphs[id][j] & (128 >> i))
        box(x + i * s, y + j * s, s, s, ink);
}
void stars(int t, int count = 26) {
  for (int i = 0; i < count; i++) {
    int x = (i * 83 + i * i * 5 - t / (1 + i % 3)) & 127, y = 11 + (i * i * 19 + 11 * i) % 52;
    dot(x, y);
    if (i % 7 == 0)
      dot(x + 1, y);
  }
}
} // namespace px

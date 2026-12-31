#pragma once
#include "Canvas.h"
namespace px {
enum { A = 1, B = 2, Stick = 4, Count = 5 };
enum Screen { Shelf, Brief, Playing, Paused, Result, Options, Controller, Duel };
struct Save {
  uint32_t tag = 0x54465431;
  int record[Count] = {};
  uint8_t dead = 18, flipX = 0, flipY = 0, swap = 0, sound = 2, hard = 0;
  bool valid() const {
    return tag == 0x54465431 && dead >= 10 && dead <= 35 && flipX < 2 && flipY < 2 && swap < 2 &&
           sound <= 4 && hard < 2;
  }
};
struct Obj {
  int x = 0, y = 0, v = 0, w = 0, type = 0, life = 0;
};
struct Spark {
  int16_t x, y, vx, vy;
  int life;
  C hue;
};
struct Input {
  int x, y, keys;
};
struct Console {
  Save save;
  const char *padName = "PIXEL404";
  Screen screen = Shelf;
  int tab = 0, game = 0, opt = 0, clock = 0, age = 0, t = 0, score = 0, stage = 1, hp = 3, inv = 0,
      combo = 0, flash = 0;
  bool won = false, dirty = false, recenter = false, connected = false, error = false,
       padExit = false, stickFail = false, serialOnly = false, newBest = false;
  int last = 0, pressed = 0, x = 0, y = 0, keys = 0, navX = 0, navY = 0, axis = 0, repeat = 0,
      chord = 0, sfx = 0;
  int left = 0, right = 0, hand = 0, link = 0;
  unsigned seed = 103;
  int rnd(int n) {
    seed = seed * 1664525u + 1013904223u;
    return (seed >> 8) % n;
  }
  Spark dust[40]{};
  unsigned tip = 0;
  void burst(int a, int b, C hue, int n = 10) {
    while (n--) {
      Spark &p = dust[tip++ % 40];
      p = {int16_t(a * 8),    int16_t(b * 8), int16_t(rnd(53) - 26),
           int16_t(-rnd(44)), 10 + rnd(9),    hue};
    }
  }
  void particles(Canvas &g) {
    for (auto &p : dust)
      if (p.life > 0)
        g.box(p.x / 8, p.y / 8, 2, 2, p.life > 6 ? p.hue : mix(ink, p.hue, p.life * 5));
  }
  void finish(bool win) {
    if (screen != Playing)
      return;
    screen = Result;
    age = 0;
    won = win;
    sfx = win ? 5 : 4;
    if (win)
      score += hp * 200;
    newBest = score > save.record[game];
    if (newBest) {
      save.record[game] = score;
      dirty = true;
    }
  }
  void hurt(int a, int b) {
    if (inv || screen != Playing)
      return;
    inv = 32;
    combo = 0;
    burst(a, b, pink, 16);
    sfx = 4;
    if (--hp <= 0)
      finish(false);
  }
  void hud(Canvas &g, const char *label, C tint) {
    g.box(0, 0, 320, 21, ink);
    g.text(8, 7, label, tint);
    g.num(63, 7, stage, white, 1, 2);
    g.num(122, 4, score, white, 2, 6);
    for (int i = 0; i < 5; i++) {
      g.box(258 + i * 11, 7, 8, 7, i < hp ? tint : slate);
      g.box(259 + i * 11, 6, 6, 9, i < hp ? tint : slate);
    }
  }
#include "Road.h"
#include "Flight.h"
#include "Forest.h"
#include "Prism.h"
#include "Keep.h"
#include "Shell.h"
};
} // namespace px

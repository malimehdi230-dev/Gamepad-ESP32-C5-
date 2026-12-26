#include "../ESP32-C5/PixelOS/Shell.h"
#include <cassert>
#include <cstdio>
using namespace px;
int main() {
  Console ui;
  for (int i = 0; i < 69; i++) {
    ui.next({});
  }
  for (int i = 0; i < 4; i++) {
    ui.home = i;
    ui.next({});
  }
  for (int j = 0; j < 14; j++) {
    ui.screen = LIBRARY;
    ui.save.secret = 1;
    ui.cart = j;
    ui.next({});
    ui.next({0, 0, 1});
    assert(ui.screen == PLAY);
    for (int i = 0; i < 24; i++)
      ui.next({0, 0, i == 3 ? 1 : 0});
    if (ui.screen == PLAY) {
      ui.next({0, 0, 4});
      assert(ui.screen == PAUSE);
      ui.next({0, 0, 1});
      assert(ui.screen == PLAY);
    }
    for (int run = 0; run < 30; run++) {
      Cartridge g{};
      g.init(j);
      int prev = 0;
      for (int i = 0; i < 1400 && !g.result; i++) {
        int held = dice(6) == 0;
        clear();
        g.run({dice(3) * 100 - 100, dice(3) * 100 - 100, held, held & ~prev});
        prev = held;
        assert(g.score >= 0 && g.score <= 99999);
      }
    }
  }
  for (int i = 4; i <= 10; i++) {
    ui.screen = (Page)i;
    ui.next({});
  }
  for (int i = 0; i < 200; i++) {
    Cartridge m{};
    m.init(8);
    bool reach[13][31] = {};
    reach[1][1] = true;
    for (int t = 0; t < 160; t++)
      for (int y = 1; y < 12; y++)
        for (int x = 1; x < 30; x++)
          if (reach[y][x])
            for (auto d : m.steps)
              if (!m.world[y + d.y][x + d.x])
                reach[y + d.y][x + d.x] = true;
    assert(reach[11][29]);
  }
  // Original slot layout must keep its 11 scores and settings at the same
  // offsets.
  static_assert(sizeof(Save) == 76 + 12);
  Save test{};
  test.best[10] = 404;
  for (int i = 10; i < 13; ++i)
    test.recordFor(i) = i;
  assert(test.recordFor(13) == 404 && test.extra[2] == 12);
  Console unlock;
  unlock.go(HOME);
  for (int i = 0; i < 4; ++i) {
    unlock.next({0, 0, 4});
    unlock.next({});
  }
  assert(unlock.screen == LIBRARY && unlock.cart == 13);
  Cartridge g{};
  g.init(10);
  for (int t = 0; t < 3000 && !g.result; t++) {
    int target = wave((g.tick + 1) * (2 + g.n / 5), 128 - g.body[g.n].y);
    int tap = mag(target - g.body[g.n].x) <= 2;
    g.run({0, 0, tap, tap});
  }
  assert(g.result == 1 && g.n == 25);
  g.init(11);
  // Find a safe window from the pavement, without changing the traffic.
  for (int i = 0; i < 4; i++) {
    bool crossed = false;
    for (int wait = 0; wait < 1000 && !crossed; ++wait) {
      Cartridge attempt = g;
      for (int j = 0; j < 6; j++) {
        attempt.run({0, -100, 0, 0});
        attempt.run({});
      }
      if (attempt.level == i + 1 && attempt.hp == 3) {
        g = attempt;
        crossed = true;
      } else
        g.run({});
    }
    assert(crossed);
  }
  assert(g.result == 1 && g.level == 4);
  g.init(12);
  for (int i = 0; i < 3000 && !g.result; i++) {
    Input m{};
    if (g.interval >= g.n * 19 && !g.queued) {
      int dir = g.body[g.level].x;
      m.x = dir == 1 ? 100 : dir == 3 ? -100 : 0;
      m.y = dir == 0 ? -100 : dir == 2 ? 100 : 0;
    }
    g.run(m);
  }
  assert(g.result == 1 && g.n == 12);
  puts("All cartridges, navigation, 420 randomized sessions and 200 mazes OK");
}

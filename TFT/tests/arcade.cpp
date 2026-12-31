#include "Arcade.h"
#include <cstdio>
#include <cassert>
#include <cstring>
using namespace px;
C pixels[76800], strips[76800];
void render(Console &c) {
  for (int j = 0; j < 12; ++j) {
    C band[6400];
    c.render({band, j * 20, j * 20 + 20});
    memcpy(strips + j * 6400, band, sizeof(band));
  }
  c.render({pixels, 0, 240});
  assert(!memcmp(strips, pixels, sizeof(pixels)));
}
void tap(Console &c, int key) {
  c.update({0, 0, key});
  c.update({0, 0, 0});
}
void basic() {
  for (int i = 0; i < 5; i++) {
    Console c;
    for (int j = 0; j < i; j++) {
      c.update({100, 0, 0});
      c.update({0, 0, 0});
    }
    assert(c.game == i);
    render(c);
    tap(c, A);
    assert(c.screen == Brief);
    render(c);
    tap(c, A);
    assert(c.screen == Playing);
    tap(c, Stick);
    assert(c.screen == Paused);
    render(c);
    int paused = c.t;
    for (int j = 0; j < 20; j++)
      c.update({0, 0, 0});
    assert(c.t == paused);
    tap(c, A);
    assert(c.screen == Playing);
    tap(c, Stick);
    for (int j = 0; j < 8; j++)
      c.update({0, 0, 0});
    tap(c, B);
    assert(c.screen == Shelf);
    c.start();
    c.score = 500;
    c.finish(true);
    render(c);
    assert(c.newBest && c.dirty);
  }
  for (int i = 1; i < 4; i++) {
    Console c;
    c.tab = i;
    tap(c, A);
    render(c);
    if (i == 1) {
      for (int j = 0; j < 80; j++)
        c.update({0, 0, 3});
      assert(c.padExit);
    } else {
      tap(c, B);
      assert(c.screen == Shelf);
    }
  }
}
void circuits() {
  for (int k = 0; k < 120; k++) {
    Console c;
    c.seed = k + 1;
    c.game = 3;
    c.start();
    for (int j = 1; j <= 6; j++) {
      assert(c.stage == j && c.screen == Playing);
      auto &r = c.grid;
      assert(r.lit < r.size * r.size);
      for (int i = 0; i < r.size * r.size && !r.delay; i++) {
        r.cursor = i;
        int n = 0;
        while (!r.delay && r.mask[i] != r.answer[i]) {
          tap(c, A);
          assert(++n <= 3);
        }
      }
      assert(r.lit == r.size * r.size);
      while (r.delay && c.screen == Playing)
        c.update({0, 0, 0});
    }
    assert(c.screen == Result && c.won);
  }
}
void stress() {
  for (int i = 0; i < 5; i++) {
    Console c;
    c.game = i;
    c.start();
    for (int j = 0; j < 12000; j++) {
      if (c.screen != Playing)
        c.start();
      int h = hash(5 + j) % 256;
      c.update({(h % 3 - 1) * 100, ((h / 3) % 3 - 1) * 100, (h >> 5) & 3});
      if (j % 139 == 0)
        render(c);
    }
  }
}
int main() {
  basic();
  circuits();
  stress();
  puts("navigation, pause, records, 720 circuits, strip equivalence and 60000 ticks passed");
}

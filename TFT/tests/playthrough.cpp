#include "Arcade.h"
#include <cassert>
#include <cstdio>
using namespace px;
void playtest(int i, int seed) {
  Console c;
  c.game = i;
  c.seed = seed;
  c.start();
  int goal = 0;
  for (int step = 0; step < 5000 && c.screen == Playing; step++) {
    int x = 0, y = 0, k = 0;
    if (i == 0) {
      int lane = 0;
      int best = -100000;
      auto &r = c.road;
      for (int side = -1; side <= 1; side++) {
        int safe = -mag(side * 74 - r.lane);
        for (auto &o : r.pack)
          if (o.life && o.y >= -32 && o.y < 320 && mag(side * 74 - o.x) < 35)
            safe += (o.type == 4 ? 1 : -2) * (320 - o.y);
        if (safe > best) {
          lane = side * 74;
          best = safe;
        }
      }
      x = cap((lane - r.lane) * 8, -100, 100);
      k = (r.fuel > 50 ? 1 : 0);
    }
    if (i == 1) {
      auto &r = c.air;
      int target = r.by, dist = 999;
      if (!r.boss)
        for (auto &o : r.ships)
          if (o.life && o.x > r.px && o.x < dist) {
            target = o.y;
            dist = o.x;
          }
      y = cap((target - r.py) * 10, -100, 100);
      k = 1;
      for (auto &o : r.hostile)
        if (o.life && mag(o.y - r.py) < 21 && o.x > r.px && o.x < r.px + 36)
          k = 3;
    }
    if (i == 2) {
      auto &r = c.run;
      if (r.ground >= 0) {
        goal = r.ground + 1;
        if (r.ground == 12)
          x = 100;
        else if (r.px / 4 - c.ledgeX(r.ground) < 31) {
          x = 100;
          k = 0;
        } else {
          x = 100;
          k = (c.last & 1) ? 0 : 1;
        }
      } else {
        k = 1;
        int aim = c.ledgeX(px::lo(goal, 12)) + 25;
        x = cap((aim - r.px / 4) * 8, -100, 100);
      }
    }
    if (i == 4) {
      auto &r = c.keep;
      k = 1;
      if (r.choice)
        k = r.choice >= 8 ? (c.hp <= 3 ? 2 : 1) : 0;
      x = cap((160 + wave(step * 3, 117) - r.px) * 13, -100, 100);
      y = cap((123 + wave(step * 3 + 64, 73) - r.py) * 13, -100, 100);
      if (!r.choice && !r.cool && step % 3 == 0)
        k = 3;
    }
    c.update({x, y, k});
  }
  assert(c.screen == Result && c.won);
  printf("G%d  %d  stage %d  t %d win %d hp %d score %d x %d\n", i, seed, c.stage, c.t, c.won, c.hp,
         c.score, c.run.px / 4);
}
int main() {
  for (int i = 0; i < 5; i++)
    if (i != 3)
      for (int j = 1; j <= 3; j++)
        playtest(i, j);
}

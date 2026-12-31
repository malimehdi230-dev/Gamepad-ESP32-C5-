// CINDER KEEP. Every cleared chamber offers a choice before the next fight.
struct Dungeon {
  int px, py, dash, cool, rate, power, cd, choice, dx, dy;
  Obj foes[11], bullets[28], darts[14];
} keep{};
void chamber() {
  auto &r = keep;
  r.px = 160;
  r.py = 141;
  r.choice = 0;
  r.dx = 1;
  r.dy = 0;
  r.dash = r.cool = r.cd = 0;
  for (auto &o : r.darts)
    o.life = 0;
  for (auto &o : r.bullets)
    o.life = 0;
  for (int i = 0; i < lo(10, stage + 3); i++) {
    int kind = i == 0 && stage % 3 == 0 ? 3 : (i + stage) % 3;
    r.foes[i] = {
        22 + i * 30, i % 2 ? 216 : 46, 0, 0, kind, kind == 3 ? 22 + stage * 2 : kind == 0 ? 3 : 2};
  }
  inv = 25;
}
void initKeep() {
  keep = Dungeon{};
  keep.rate = 6;
  keep.power = 1;
  chamber();
}
static int norm(int dx, int dy) {
  int a = mag(dx), b = mag(dy);
  return hi(1, hi(a, b) + lo(a, b) * 3 / 8);
}
void raid() {
  auto &r = keep;
  if (r.choice) {
    if (r.choice < 8) {
      ++r.choice;
      return;
    }
    if (pressed & 3) {
      if (pressed & A) {
        if (r.rate > 4)
          r.rate--;
        else
          r.power++;
      } else
        hp = lo(5, hp + (save.hard ? 2 : 3));
      stage++;
      chamber();
      sfx = 3;
    }
    return;
  }
  if (r.cool)
    --r.cool;
  if (r.cd)
    --r.cd;
  if (!r.dash && (x || y)) {
    r.dx = x;
    r.dy = y;
  }
  if (!r.cool && (pressed & B)) {
    r.dash = 6;
    r.cool = 38;
    sfx = 3;
  }
  int n = norm(r.dx, r.dy);
  r.px = cap(r.px + (r.dash ? r.dx * 12 / n : x / 20), 16, 303);
  r.py = cap(r.py + (r.dash ? r.dy * 12 / n : y / 20), 37, 218);
  if (r.dash)
    burst(r.px, r.py, gold, 2);
  int nearest = 999, count = 0;
  Obj *target = nullptr;
  for (auto &e : r.foes)
    if (e.life > 0) {
      count++;
      int dx = r.px - e.x, dy = r.py - e.y, d = norm(dx, dy);
      if (d < nearest) {
        target = &e;
        nearest = d;
      }
      int sp = e.type == 0   ? 2
               : e.type == 1 ? (d < 72    ? -1
                                : d < 131 ? 0
                                          : 1)
               : e.type == 2 ? ((t % 45) < 9 ? 5 : 1)
                             : 1;
      e.v += dx * sp * 16 / d;
      e.w += dy * sp * 16 / d;
      e.x = cap(e.x + e.v / 16, 14, 305);
      e.y = cap(e.y + e.w / 16, 38, 215);
      e.v %= 16;
      e.w %= 16;
      if (e.type == 1 && t % (44 - stage * 2) == 0)
        fire(r.bullets, e.x, e.y, dx * 5 / d, dy * 5 / d, 0);
      if (e.type == 3 && t % 24 == 0)
        for (int i = 0; i < 8; i++) {
          int u = wave(32 * i + 64 + t, 6), v = wave(32 * i + 128 + t, 6);
          fire(r.bullets, e.x, e.y, u, v, 1);
        }
      if (d < (e.type == 3 ? 21 : 14)) {
        if (r.dash) {
          --e.life;
          if (e.life == 0) {
            score += 95;
            burst(e.x, e.y, gold);
          }
        } else
          hurt(r.px, r.py);
      }
    }
  if (screen != Playing)
    return;
  if (!count) {
    score += 350;
    if (stage >= 7)
      finish(true);
    else {
      r.choice = 1;
      sfx = 3;
    }
    return;
  }
  if (target && (keys & A) && !r.cd) {
    fire(r.darts, r.px, r.py, (target->x - r.px) * 11 / nearest, (target->y - r.py) * 11 / nearest,
         0, 28);
    r.cd = r.rate;
    sfx = 1;
  }
  for (auto &o : r.bullets)
    if (o.life) {
      o.x += o.v;
      o.y += o.w;
      if (o.x < 8 || o.x > 312 || o.y < 29 || o.y > 228)
        o.life = 0;
      if (norm(o.x - r.px, o.y - r.py) < 11) {
        if (!r.dash)
          hurt(r.px, r.py);
        o.life = 0;
      }
    }
  for (auto &o : r.darts)
    if (o.life > 0) {
      o.x += o.v;
      o.y += o.w;
      --o.life;
      for (auto &e : r.foes)
        if (e.life > 0 && norm(o.x - e.x, o.y - e.y) < (e.type == 3 ? 16 : 11)) {
          o.life = 0;
          e.life -= r.power;
          burst(e.x, e.y, gold, 4);
          if (e.life <= 0) {
            score += 95;
            sfx = 2;
            burst(e.x, e.y, pink);
          }
          break;
        }
    }
  if (r.dash)
    --r.dash;
}
void demon(Canvas &g, int a, int b, int kind) {
  C c = kind == 0 ? pink : kind == 1 ? violet : kind == 2 ? gold : rgb(0xf94533);
  int k = kind == 3 ? 2 : 1;
  g.panel(a - 7 * k, b - 5 * k, 14 * k, 12 * k, c);
  for (int s = -1; s <= 1; s += 2)
    g.box(a + s * 5 * k - k, b - 9 * k, 3 * k, 6 * k, c);
  g.box(a - 5 * k, b - 2 * k, 10 * k, 5 * k, ink);
  g.box(a - 3 * k, b - k, 2 * k, 2 * k, white);
  g.box(a + 2 * k, b - k, 2 * k, 2 * k, white);
}
void drawKeep(Canvas &g, bool demo) {
  int k = demo ? clock : t;
  g.grad(0, 240, rgb(0x502038), rgb(0x1e132b));
  for (int j = 1; j <= 9; j++)
    if (g.hits(j * 24, 23))
      for (int i = 0; i < 14; i++) {
        int a = i * 25 - 12 * (j % 2);
        g.box(a, j * 24, 24, 23, mix(ink, rgb(0x793249), 9 + hash(i * 45 + j) % 5));
        g.box(a + 4, j * 24 + 3, 8, 1, rgb(0x533045));
      }
  for (int i = 0; i < 8; i++)
    for (int h = 23; h <= 221; h += 198) {
      int xx = 21 + 40 * i;
      g.disc(xx, h, 8, rgb(0x933042));
      g.disc(xx, h, 5, pink);
      g.star(xx, h - 2, 3, gold);
    }
  auto &r = keep;
  if (demo) {
    for (int i = 0; i < 7; i++)
      demon(g, 39 + i * 40, 102 + wave(k * 3 + i * 57, 38), i % 4);
    ranger(g, 160 + wave(k * 4, 40), 150, true, true);
    return;
  }
  for (auto &o : r.foes)
    if (o.life > 0) {
      demon(g, o.x, o.y, o.type);
      if (o.type == 3)
        g.bar(o.x - 16, o.y + 16, 32, 3, o.life, 22 + stage * 2, pink);
    }
  for (auto &o : r.bullets)
    if (o.life) {
      g.disc(o.x, o.y, 4, pink);
      g.disc(o.x, o.y, 2, gold);
    }
  for (auto &o : r.darts)
    if (o.life)
      g.star(o.x, o.y, 4, ice);
  if (!inv || t % 4 < 2)
    ranger(g, r.px, r.py + 9, r.dx >= 0, t % 6 < 3);
  hud(g, "CHAMBER", gold);
  g.bar(0, 236, 320, 4, 38 - r.cool, 38, ice);
  if (r.choice) {
    g.panel(37, 78, 246, 86, ink);
    g.center(160, 92, "ROOM CLEAR", gold, 2);
    g.center(160, 123, r.rate > 4 ? "A   FASTER SHOTS" : "A   MORE DAMAGE", ice);
    g.center(160, 141, save.hard ? "B   HEAL 2 HEARTS" : "B   HEAL 3 HEARTS", white);
  }
}

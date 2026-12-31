// STARLANCE. Separate pools make boss barrages independent of player fire.
struct Flight {
  int px, py, heat, cd, weapon, boss, by, waveTime, shield;
  Obj ships[10], shots[20], hostile[38], gem;
} air{};
void initFlight() {
  air = Flight{};
  air.px = 39;
  air.py = 116;
  air.heat = 65;
}
template <int N> void fire(Obj (&pool)[N], int x, int y, int vx, int vy, int kind, int hp = 1) {
  for (auto &o : pool)
    if (o.life <= 0) {
      o = {x, y, vx, vy, kind, hp};
      return;
    }
}
void fly() {
  auto &r = air;
  int u = ++r.waveTime;
  r.px = cap(r.px + x / 13, 14, 219);
  r.py = cap(r.py + y / 13, 36, 223);
  if (r.cd)
    --r.cd;
  if (r.shield)
    --r.shield;
  if ((keys & A) && !r.cd) {
    fire(r.shots, r.px + 11, r.py, 12, 0, 0);
    if (r.weapon > 0)
      fire(r.shots, r.px + 8, r.py - 5, 11, -1, 1);
    if (r.weapon > 1)
      fire(r.shots, r.px + 8, r.py + 5, 11, 1, 1);
    r.cd = 4;
    sfx = 1;
  }
  if (t % 3 == 0)
    r.heat = lo(100, r.heat + 1);
  if ((pressed & B) && r.heat >= 50) {
    r.heat -= 50;
    r.shield = 30;
    sfx = 3;
    for (auto &o : r.hostile)
      o.life = 0;
    burst(r.px, r.py, ice, 15);
  }
  int waveLen = 345;
  if (u < 260 && u % (46 - 4 * stage) == 1) {
    int h = rnd(116) + 64;
    for (int j = -1; j <= 1; j++)
      fire(r.ships, 332 + mag(j) * 24, h + j * 25, -3 - stage, j, j + 1, stage + 1);
  }
  if (u == waveLen) {
    r.boss = 20 + 14 * stage;
    r.by = 123;
    sfx = 3;
  }
  if (r.boss > 0) {
    r.by = 124 + wave(u * (stage + 1), 63);
    if (u % (23 - 2 * stage - 3 * save.hard) == 0) {
      int aim = cap((r.py - r.by) / 29, -3, 3);
      for (int j = -stage; j <= stage; j++)
        fire(r.hostile, 257, r.by, -5 - stage, aim + j * 2, 1);
    }
    if (u % 64 == 0)
      for (int k = 42; k < 229; k += 26)
        if (mag(k - r.by) > 29)
          fire(r.hostile, 293, k, -5, 0, 2);
  }
  for (auto &o : r.ships)
    if (o.life > 0) {
      o.x += o.v;
      o.y += wave(u * 4 + o.type * 55, 3);
      if (o.x < -13) {
        o.life = 0;
        continue;
      }
      if (o.x < 298 && o.x > 100 && (u + o.type * 17) % (61 - stage * 5) == 0)
        fire(r.hostile, o.x, o.y, -6, cap((r.py - o.y) * 6 / (o.x + 1), -4, 4), 0);
      if (mag(o.x - r.px) < 19 && mag(o.y - r.py) < 13) {
        o.life = 0;
        if (!r.shield)
          hurt(r.px, r.py);
        else
          score += 40;
      }
    }
  for (auto &o : r.shots)
    if (o.life) {
      o.x += o.v;
      o.y += o.w;
      if (o.x > 325 || o.y < 21 || o.y > 239) {
        o.life = 0;
        continue;
      }
      for (auto &e : r.ships)
        if (e.life && mag(e.x - o.x) < 15 && mag(e.y - o.y) < 11) {
          o.life = 0;
          if (--e.life == 0) {
            score += 100 + 10 * lo(++combo, 14);
            sfx = 2;
            burst(e.x, e.y, gold);
            r.heat = lo(100, r.heat + 6);
            if (combo % 4 == 0)
              r.gem = {e.x, e.y, -3, 0, 0, 1};
          }
          break;
        }
      if (o.life && r.boss > 0 && o.x >= 252 && mag(o.y - r.by) < 28) {
        o.life = 0;
        score += 12;
        burst(258, o.y, ice, 2);
        if (--r.boss == 0) {
          burst(280, r.by, gold, 32);
          score += 750;
          sfx = 3;
          if (stage == 3) {
            finish(true);
            return;
          }
          stage++;
          if (!save.hard)
            hp = lo(5, hp + 1);
          r.waveTime = 0;
          r.weapon = lo(2, r.weapon + 1);
          r.heat = 100;
        }
      }
    }
  for (auto &o : r.hostile)
    if (o.life) {
      o.x += o.v;
      o.y += o.w;
      if (o.x < 0 || o.y < 22 || o.y > 240)
        o.life = 0;
      if (mag(o.x - r.px) < (r.shield ? 20 : 9) && mag(o.y - r.py) < (r.shield ? 20 : 7)) {
        o.life = 0;
        if (!r.shield)
          hurt(r.px, r.py);
        else
          score += 8;
      }
    }
  auto &k = r.gem;
  if (k.life) {
    k.x -= 3;
    if (k.x < 0)
      k.life = 0;
    if (mag(k.x - r.px) < 16 && mag(k.y - r.py) < 16) {
      k.life = 0;
      r.weapon = lo(2, r.weapon + 1);
      score += 175;
      sfx = 3;
    }
  }
}
void ship(Canvas &g, int x0, int y0, bool hero, C c, int tick) {
  int dir = hero ? 1 : -1;
  g.box(x0 - dir * 14 - 3, y0 - 1, 8, 3, gold);
  for (int i = -9; i <= 9; i++) {
    int h = mag(i);
    int u = hi(0, 10 - h * 2);
    int l = -9 + h / 2 - (h > 6 ? 5 : 0), r = 4 - h + u;
    g.box(x0 + (hero ? l : -r), y0 + i, r - l, 1, h < 3 ? white : h < 6 ? c : mix(c, ink, 11));
  }
  g.box(x0 - 3, y0 - 2, 7, 4, ink);
  g.box(x0 - 1, y0 - 2, 4, 2, ice);
  if (hero)
    g.box(x0 - 22 - tick % 4, y0 - 1, 14 + tick % 4, 2, ice);
}
void flagship(Canvas &g, int y0, int tick) {
  for (int s = -1; s <= 1; s += 2) {
    for (int j = 0; j < 37; j++) {
      int w = 37 - mag(18 - j);
      g.box(282 - w, y0 + s * j, w + 23, 1, j < 14 ? violet : j < 28 ? rgb(0x6247a4) : pink);
    }
    g.panel(238, y0 + s * 24 - 6, 46, 12, ink);
    g.box(240, y0 + s * 24 - 3, 22, 6, pink);
    g.box(239, y0 + s * 24 - 1, 19, 2, gold);
  }
  g.disc(277, y0, 21, ink);
  g.disc(277, y0, 17, pink);
  g.disc(277, y0, 13, slate);
  g.disc(274, y0, 7 + wave(tick * 8, 2), gold);
  g.star(272, y0, 7, white);
}
void drawFlight(Canvas &g, bool demo) {
  int k = demo ? clock : t;
  g.grad(0, 240, rgb(0x090d29), rgb(0x43206a));
  g.disc(98, 90, 55, rgb(0x5046a2));
  g.disc(110, 96, 51, rgb(0x262663));
  for (int j = 0; j < 3; j++)
    g.line(5, 120 + j, 187, 60 + j, rgb(0x875bae));
  for (int i = 0; i < 92; i++) {
    unsigned h = hash(i + 4);
    int xx = 319 - int((h + k * (1 + i % 5)) % 330);
    g.box(xx, h % 236, 1 + i % 4, 1, i % 4 ? fog : white);
  }
  auto &r = air;
  if (demo) {
    flagship(g, 111 + wave(k * 2, 35), k);
    ship(g, 58, 115 + wave(k * 3, 36), true, ice, k);
    for (int i = 0; i < 3; i++)
      ship(g, 178 + 17 * i, 82 + i * 33 + wave(k * 2, 10), false, pink, k);
    for (int j = 0; j < 6; j++)
      g.box(62 + (k * 9 + j * 31) % 154, 116 + wave(k * 3 - j * 10, 36), 10, 2, ice);
    return;
  }
  for (auto &o : r.ships)
    if (o.life)
      ship(g, o.x, o.y, false, o.type == 2 ? gold : pink, k);
  if (r.boss > 0) {
    flagship(g, r.by, k);
    g.bar(82, 27, 156, 4, r.boss, 20 + stage * 14, pink);
  }
  for (auto &o : r.hostile)
    if (o.life) {
      g.disc(o.x, o.y, 4, pink);
      g.disc(o.x, o.y, 2, gold);
    }
  for (auto &o : r.shots)
    if (o.life)
      g.box(o.x - 5, o.y - 1, 11, 3, o.type ? gold : ice);
  if (r.gem.life) {
    g.disc(r.gem.x, r.gem.y, 7, ice);
    g.center(r.gem.x, r.gem.y - 3, "+", ink);
  }
  if (r.shield) {
    g.disc(r.px, r.py, 20, ice);
    g.disc(r.px, r.py, 18, slate);
  }
  if (!inv || k % 4 < 2)
    ship(g, r.px, r.py, true, ice, k);
  hud(g, "WAVE", ice);
  g.bar(0, 236, 320, 4, r.heat, 100, r.heat >= 50 ? ice : gold);
}

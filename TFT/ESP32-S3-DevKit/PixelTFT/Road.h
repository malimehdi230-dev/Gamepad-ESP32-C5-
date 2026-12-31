// APEX RUN. World lane coordinates project into a moving vanishing point.
struct Race {
  int lane, steer, speed, fuel, meters, timer;
  bool boost;
  Obj pack[7];
} road{};
int bend(int d) { return wave(d / 15, 52) + wave(d / 9 + 95, 20); }
void spawnCar(Obj &o, int z) {
  o = {rnd(3) * 74 - 74, z, 4 + rnd(5), rnd(256), rnd(5), 1};
  for (auto &q : road.pack)
    if (&o != &q && mag(q.y - z) < 120 && q.x == o.x)
      o.x = o.x < 74 ? o.x + 74 : -74;
}
void initRoad() {
  road = Race{};
  road.timer = 25 * (save.hard ? 19 : 23);
  road.fuel = 60;
  road.speed = 9;
  int z = 390;
  for (auto &o : road.pack) {
    spawnCar(o, z);
    z += 250;
  }
}
void drive() {
  auto &r = road;
  r.boost = (keys & A) && r.fuel > 0 && !(keys & B);
  if (r.boost)
    r.fuel--;
  else if (!(keys & A) && t % 6 == 0)
    r.fuel = lo(100, r.fuel + 1);
  int target = (keys & B) ? 7 : r.boost ? 27 : 16 + stage;
  r.speed += sign(target - r.speed);
  r.steer = (r.steer * 2 + x * 9 / 100) / 3;
  int next = r.meters + r.speed;
  r.lane = cap(r.lane + r.steer - (bend(next) - bend(r.meters)) * r.speed / 22, -117, 117);
  if (mag(r.lane) > 104) {
    r.speed = lo(10, r.speed);
    if (t % 2 == 0)
      burst(160 + r.lane, 213, gold, 2);
  }
  r.meters += r.speed;
  score += r.speed / 6;
  for (auto &o : r.pack) {
    o.y -= hi(3, r.speed - o.v);
    int dx = mag(r.lane - o.x - wave(t * 2 + o.w, 9));
    if (o.life && mag(o.y) < 39 && dx < 30) {
      if (o.type == 4) {
        r.fuel = lo(100, r.fuel + 35);
        score += 120;
        sfx = 2;
        burst(160 + r.lane, 184, ice);
      } else if (!inv) {
        hurt(160 + r.lane, 192);
        r.speed = 6;
      }
      o.life = 0;
    }
    if (o.y < -42 && o.life) {
      o.life = 0;
      if (dx < 49 && o.type != 4) {
        score += 80 + 20 * lo(10, ++combo);
        flash = 17;
        sfx = 2;
        r.fuel = lo(100, r.fuel + 12);
      }
    }
    if (o.y < -95) {
      int far = 0;
      for (auto &q : r.pack)
        far = hi(far, q.y);
      spawnCar(o, far + 166 + rnd(76));
    }
  }
  if (screen != Playing)
    return;
  if (r.meters >= stage * 8700) {
    if (stage == 3) {
      finish(true);
      return;
    }
    stage++;
    if (!save.hard)
      hp = lo(hp + 1, 5);
    r.timer += 25 * (save.hard ? 18 : 21);
    r.fuel = lo(100, r.fuel + 32);
    score += 400;
    sfx = 3;
  }
  if (--r.timer <= 0)
    finish(false);
}
void coupe(Canvas &g, int cx, int y0, int size, C paint, bool jet) {
  if (!g.hits(y0 - size * 2 / 3, size))
    return;
  auto p = [&](int x, int y, int w, int h, C c) {
    g.box(cx + x * size / 54, y0 + y * size / 54, hi(1, w * size / 54), hi(1, h * size / 54), c);
  };
  p(-27, -3, 54, 5, ink);
  p(-23, -14, 9, 15, ink);
  p(14, -14, 9, 15, ink);
  p(-16, -28, 32, 12, paint);
  p(-19, -25, 38, 12, paint);
  p(-14, -26, 28, 8, ink);
  p(-16, -23, 32, 6, ink);
  p(-12, -25, 12, 2, ice);
  p(-24, -19, 48, 14, paint);
  p(-26, -16, 52, 9, paint);
  p(-24, -15, 48, 9, mix(ink, paint, 16));
  p(-19, -10, 38, 7, ink);
  p(-25, -21, 50, 2, ink);
  p(-24, -20, 48, 1, white);
  for (int i = -22; i <= 8; i += 30) {
    p(i, -15, 14, 4, pink);
    p(i + 1, -15, 11, 2, white);
  }
  p(-5, -11, 10, 4, gold);
  p(-23, -6, 46, 2, paint);
  for (int i = -16; i <= 11; i += 27) {
    p(i, -4, 5, 3, fog);
    if (jet) {
      p(i, -1, 5, 7, ice);
      p(i + 1, 1, 3, 10, white);
    }
  }
}
void drawRoad(Canvas &g, bool demo) {
  int d = demo ? clock * 14 : road.meters, level = demo ? 1 : stage, curve = bend(d);
  C sky = level == 1 ? rgb(0x442485) : level == 2 ? rgb(0x193172) : ink;
  C dusk = level == 1 ? rgb(0xff7756) : level == 2 ? ice : rgb(0xf752ae);
  g.grad(0, 96, sky, dusk);
  if (g.top < 96) {
    for (int i = 0; i < 30; i++)
      g.dot(hash(i) % 320, hash(200 + i) % 48, white);
    g.disc(217 - curve / 4, 60, 31, gold);
    for (int i = 0; i < 5; i++)
      g.box(182 - curve / 4, 57 + i * 6, 69, 1 + i / 2, mix(pink, dusk, 16));
    for (int i = -2; i < 36; i++) {
      int h = hash(i + 32) % 33 + 9, xx = 10 * i - curve / 5;
      g.box(xx, 95 - h, 9, h, sky);
      g.box(xx + 2, 90 - h, 5, 7, sky);
      for (int j = 98 - h; j < 90; j += 5)
        g.box(xx + 2, j, 3, 1, (i & 1) ? pink : gold);
    }
    g.box(0, 90, 320, 6, ink);
  }
  for (int j = hi(g.top, 94); j < g.end; j++) {
    int z = j - 94, c = 160 + curve * (132 - z) * (132 - z) / 17424, w = 13 + z * 11 / 10;
    int u = d + 72000 / (z + 9), s = w / 17 + 1;
    g.box(0, j, 320, 1, (u / 160) & 1 ? rgb(0x392351) : rgb(0x2d1c48));
    g.box(c - w - s, j, 2 * w + 2 * s, 1, (u / 116) & 1 ? pink : white);
    g.box(c - w, j, w * 2, 1, (u / 180) & 1 ? rgb(0x22233e) : rgb(0x292944));
    if ((u / 112) & 1)
      for (int side = -1; side <= 1; side += 2)
        g.box(c + side * w / 3, j, 1 + z / 42, 1, fog);
  }
  for (int i = 0; i < 7; i++) {
    int z = ((d / 6 + i * 31) % 217);
    z = z * z / 320;
    for (int k = -1; k <= 1; k += 2) {
      int xx = 160 + curve * (132 - z) * (132 - z) / 17424 + k * (16 + z * 13 / 10);
      g.box(xx, 85 + z / 2, 2 + z / 36, 10 + z / 2, ink);
      g.box(xx, 86 + z / 2, 2 + z / 36, 5 + z / 7, k == 1 ? pink : ice);
    }
  }
  // Far vehicles first, including when the queue wraps.
  for (int depth = 7; depth >= 0; --depth)
    for (int i = 0; i < 7; i++) {
      Obj o = demo ? Obj{(i % 3 - 1) * 74, 180 + i * 202, 0, 0, i % 5, 1} : road.pack[i];
      if (o.y < -88 || o.y / 250 != depth || (!o.life && o.type == 4))
        continue;
      int z = 107 * 235 / (235 + o.y), cx = 160 + curve * (132 - z) * (132 - z) / 17424 +
                                            (o.x + wave((demo ? clock : t) * 2 + o.w, 9)) * z / 107;
      int sz = hi(6, 46 * z / 107);
      if (o.type == 4) {
        g.disc(cx, 90 + z, sz / 5, ice);
        g.star(cx, 90 + z, sz / 7, white);
      } else
        coupe(g, cx, 94 + z, sz,
              o.type == 0   ? gold
              : o.type == 1 ? ice
              : o.type == 2 ? violet
                            : white,
              false);
    }
  if (demo || !inv || t % 4 < 2)
    coupe(g, 160 + (demo ? wave(clock * 2, 14) + curve / 3 : road.lane), demo ? 145 : 206,
          demo ? 39 : 56, pink, demo || road.boost);
  if (!demo) {
    hud(g, "SECTOR", pink);
    g.box(0, 219, 320, 21, ink);
    g.text(8, 226, "NITRO", ice);
    g.bar(44, 226, 74, 7, road.fuel, 100, ice);
    g.num(139, 225, road.speed * 11, white, 1, 3);
    g.text(162, 225, "KM/H", fog);
    g.text(235, 225, "TIME", fog);
    g.num(269, 223, (road.timer + 24) / 25, road.timer < 125 ? pink : gold, 2, 2);
    g.bar(0, 21, 320, 2, road.meters, 26100, pink);
    if (flash)
      g.center(160, 47, "NEAR MISS", white, 2);
  }
}

// PRISM GRID. A randomized spanning tree guarantees a solution.
struct Circuit {
  int size, cursor, moves, lit, time, delay;
  uint8_t mask[36], answer[36], on[36];
} grid{};
static int rotate(int m) { return (m * 2 & 15) | (m >> 3); }
int adjacent(int i, int dir) {
  int n = grid.size;
  if (dir == 0)
    return i >= n ? i - n : -1;
  if (dir == 1)
    return i % n == n - 1 ? -1 : i + 1;
  if (dir == 2)
    return i + n < n * n ? i + n : -1;
  return i % n ? i - 1 : -1;
}
void propagate() {
  auto &r = grid;
  int q[36] = {}, at = 0;
  for (auto &b : r.on)
    b = 0;
  r.on[0] = 1;
  r.lit = 1;
  while (at < r.lit) {
    int i = q[at++];
    for (int d = 0; d < 4; d++) {
      int j = adjacent(i, d);
      if (j >= 0 && !r.on[j] && (r.mask[i] & (1 << d)) && (r.mask[j] & (1 << ((d + 2) % 4)))) {
        r.on[j] = 1;
        q[r.lit++] = j;
      }
    }
  }
}
void initPrism() {
  grid = Circuit{};
  auto &r = grid;
  r.size = lo(6, 3 + (stage / 2));
  int n = r.size * r.size;
  r.time = (save.hard ? 65 : 105) * n;
  int q[36] = {}, len = 1;
  while (len < n) {
    int i = q[rnd(len)], d = rnd(4), j = adjacent(i, d);
    if (j <= 0 || r.answer[j])
      continue;
    r.answer[i] |= 1 << d;
    r.answer[j] = 1 << ((d + 2) % 4);
    q[len++] = j;
  }
  for (int i = 0; i < n; i++) {
    r.mask[i] = r.answer[i];
    int k = rnd(4);
    while (k--)
      r.mask[i] = rotate(r.mask[i]);
  }
  propagate();
  if (r.lit == n) {
    r.mask[n - 1] = rotate(r.mask[n - 1]);
    propagate();
  }
}
void puzzle() {
  auto &r = grid;
  if (r.delay) {
    if (!--r.delay) {
      if (stage == 6)
        finish(true);
      else {
        stage++;
        initPrism();
      }
    }
    return;
  }
  int j = navX   ? adjacent(r.cursor, navX > 0 ? 1 : 3)
          : navY ? adjacent(r.cursor, navY > 0 ? 2 : 0)
                 : -1;
  if (j >= 0) {
    r.cursor = j;
    sfx = 1;
  }
  if (pressed & 3) {
    int n = (pressed & A) ? 1 : 3;
    auto &v = r.mask[r.cursor];
    while (n--)
      v = rotate(v);
    ++r.moves;
    int old = r.lit;
    propagate();
    sfx = old < r.lit ? 2 : 1;
    if (r.lit == r.size * r.size) {
      score += 400 + hi(0, r.time / 2 - 4 * r.moves);
      r.delay = 20;
      sfx = 3;
      return;
    }
  }
  if (--r.time <= 0) {
    if (--hp == 0)
      finish(false);
    else {
      r.time = 60 * r.size * r.size;
      sfx = 4;
    }
  }
}
void tile(Canvas &g, int cx, int cy, int a, int m, bool on, bool hot) {
  C c = on ? ice : rgb(0x7782ad);
  g.panel(cx - a, cy - a, 2 * a + 1, 2 * a + 1, hot ? gold : on ? rgb(0x155164) : slate);
  if (hot)
    g.panel(cx - a + 2, cy - a + 2, 2 * a - 3, 2 * a - 3, ink);
  if (m & 1)
    g.box(cx - 2, cy - a - 1, 5, a + 1, c);
  if (m & 2)
    g.box(cx, cy - 2, a + 2, 5, c);
  if (m & 4)
    g.box(cx - 2, cy, 5, a + 2, c);
  if (m & 8)
    g.box(cx - a - 1, cy - 2, a + 1, 5, c);
  g.disc(cx, cy, 5, c);
  g.disc(cx, cy, 2, on ? white : ink);
}
void drawPrism(Canvas &g, bool demo) {
  g.grad(0, 240, rgb(0x322562), ink);
  if (demo) {
    for (int i = 0; i < 54; i++)
      tile(g, 16 + (i % 9) * 36, 27 + (i / 9) * 36, 16, 3 + hash(i) % 12, (i + clock / 4) % 18 < 10,
           i == 22);
    return;
  }
  auto &r = grid;
  hud(g, "CIRCUIT", violet);
  int w = 192 / r.size;
  for (int i = 0; i < r.size * r.size; i++) {
    int cx = 9 + w / 2 + i % r.size * w, cy = 30 + w / 2 + i / r.size * w;
    tile(g, cx, cy, w / 2 - 2, r.mask[i], r.on[i], i == r.cursor);
    if (i == 0)
      g.star(cx, cy, 7, gold);
  }
  g.panel(208, 30, 105, 192, ink);
  g.text(220, 46, "POWER", ice);
  g.num(220, 61, r.lit, white, 2, 2);
  g.text(247, 65, "/", fog);
  g.num(257, 61, r.size * r.size, white, 2);
  g.text(220, 93, "MOVES", fog);
  g.num(220, 108, r.moves, white, 2);
  g.text(220, 141, "TIME", fog);
  g.num(220, 156, (r.time + 24) / 25, r.time < 200 ? pink : gold, 2);
  g.text(220, 191, r.delay ? "ONLINE" : "A TURN R", ice);
  g.text(220, 204, r.delay ? "" : "B TURN L", fog);
}

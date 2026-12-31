// MOSSFALL. Positions use quarter-pixels. Landings test crossed surfaces.
struct Run {
  int px, py, vx, vy, ground, coyote, queue, dash, cool, checkpoint, gems, stomped, cam;
} run{};
int ledgeX(int i) {
  return i * 108 + (i > 1 && i < 12 && i % 4 == 2 ? wave(t * 3 + i * 50, 14) : 0);
}
int ledgeY(int i) {
  static const int h[][13] = {{179, 148, 121, 164, 132, 110, 130, 169, 142, 114, 150, 120, 102},
                              {158, 126, 152, 123, 149, 118, 106, 135, 165, 141, 118, 144, 121},
                              {131, 158, 131, 109, 139, 164, 130, 106, 125, 160, 137, 120, 146},
                              {166, 137, 111, 142, 115, 148, 176, 148, 121, 146, 117, 145, 118}};
  return h[(stage - 1) % 4][i] + ((i == 4 || i == 8) ? wave(t * 3, 10) : 0);
}
int span(int i) { return i == 12 ? 108 : 88 - (stage - 1) * 6; }
int beetle(int i) { return ledgeX(i) + span(i) / 2 + wave(t * 5 + i * 33, 20); }
void respawn() {
  run.px = (run.checkpoint * 108 + 23) * 4;
  run.py = ledgeY(run.checkpoint) * 4;
  run.ground = run.checkpoint;
  run.vx = run.vy = run.dash = run.cool = run.queue = 0;
  run.coyote = 3;
}
void initForest() {
  run = Run{};
  respawn();
}
void climb() {
  auto &r = run;
  if (r.cool > 0)
    --r.cool;
  if (r.ground >= 0)
    r.coyote = 3;
  else if (r.coyote)
    --r.coyote;
  if (pressed & A)
    r.queue = 4;
  if (r.queue && r.coyote) {
    r.vy = -40;
    r.ground = -1;
    r.coyote = r.queue = 0;
    sfx = 2;
  }
  if (r.queue)
    --r.queue;
  if ((pressed & B) && !r.cool) {
    r.dash = 5;
    r.cool = 27;
    r.vy = 0;
    r.ground = -1;
    r.vx = x < -15 ? -39 : 39;
    sfx = 3;
  }
  if (r.dash) {
    r.dash--;
    burst(r.px / 4 - r.cam, r.py / 4 - 5, ice, 1);
  } else {
    int want = x * 19 / 100;
    r.vx += cap(want - r.vx, -5, 5);
    r.vy = lo(39, r.vy + ((keys & A) ? 3 : 5));
  }
  int prev = r.py;
  r.px = cap(r.px + r.vx, 16, 1395 * 4);
  r.py += r.vy;
  if (r.py < 160) {
    r.py = 160;
    r.vy = 0;
  }
  int world = r.px / 4, feet = r.py / 4;
  r.cam = cap(world - 92, 0, 1084);
  int old = r.ground;
  r.ground = -1;
  for (int i = 0; i <= 12; i++) {
    int a = ledgeX(i), h = ledgeY(i), w = span(i);
    if (world < a - 4 || world > a + w + 4)
      continue;
    if (r.vy >= 0 && (prev <= h * 4 || i == old) && feet >= h - 1) {
      r.ground = i;
      r.vy = 0;
      r.py = h * 4;
      feet = h;
      if (i % 4 == 0 && i < 12 && r.checkpoint < i) {
        r.checkpoint = i;
        score += 125;
        sfx = 2;
      }
    }
    if (!(r.gems & (1 << i)) && mag(world - a - w / 2) < 14 && mag(feet - h + 26) < 22) {
      r.gems |= 1 << i;
      score += 75;
      sfx = 2;
      burst(world - r.cam, h - 32, gold);
    }
    if (i % 3 == 2 && i != 8 && !(r.stomped & (1 << i)) && mag(world - beetle(i)) < 13 &&
        feet > h - 17 && feet <= h + 8) {
      if (r.dash || (r.vy >= 0 && prev <= (h - 9) * 4)) {
        r.stomped |= 1 << i;
        r.vy = -19;
        r.ground = -1;
        score += 150;
        burst(world - r.cam, h - 10, pink);
        sfx = 2;
      } else if (!inv) {
        hurt(world - r.cam, feet);
        r.vy = -24;
        r.vx = -15;
        r.ground = -1;
      }
    }
  }
  if (feet > 258) {
    inv = 0;
    hurt(world - r.cam, 215);
    respawn();
    r.cam = hi(0, r.px / 4 - 92);
  }
  if (r.ground == 12 && world > 1352 && screen == Playing) {
    score += 600;
    if (stage == 4)
      finish(true);
    else {
      stage++;
      if (!save.hard)
        hp = lo(5, hp + 1);
      initForest();
      sfx = 3;
    }
  }
}
void ranger(Canvas &g, int a, int b, bool rightward, int step) {
  int s = rightward ? 1 : -1;
  g.box(a - 6, b - 9, 12, 6, rgb(0x263754));
  g.box(a - 5, b - 4, 4, 4, ink);
  g.box(a + 2, b - 4, 4, step ? 2 : 4, ink);
  g.box(a - (s > 0 ? 16 : 0), b - 10, 16, 3, pink);
  g.panel(a - 7, b - 19, 14, 12, gold);
  g.box(a - 5 + s * 2, b - 15, 10, 6, ink);
  g.box(a + s * 3 - 1, b - 14, 2, 3, white);
  g.box(a - 6, b - 10, 12, 3, pink);
}
void drawForest(Canvas &g, bool demo) {
  int k = demo ? clock : t, cam = demo ? (k * 2) % 940 : run.cam;
  C sky[] = {rgb(0x205879), rgb(0x502558), rgb(0x0e3547), rgb(0x241646)};
  g.grad(0, 203, sky[(stage - 1) % 4],
         stage == 2   ? pink
         : stage == 3 ? ice
         : stage == 4 ? violet
                      : rgb(0xffde90));
  g.disc(221, 65, 32, rgb(0xffecb1));
  for (int layer = 0; layer < 2; layer++)
    for (int i = 0; i < 19; i++) {
      int x0 = i * 24 - (cam / (7 - 3 * layer)) % 96;
      int h = 55 + layer * 37 + int(hash(i + layer * 44) % 49);
      C c = layer ? rgb(0x287471) : rgb(0x538b88);
      g.box(x0, h + 21, 24, 180, c);
      g.disc(x0 + 12, h + 20, 16, c);
    }
  for (int i = 0; i < 10; i++) {
    int xx = i * 54 - (cam / 2) % 108, yy = 95 + hash(i * 25) % 82;
    g.box(xx, yy, 6, 140, rgb(0x154752));
    for (int j = 0; j < 6; j++)
      g.box(xx - j * 3, yy + j * 6, 6 + j * 6, 7, rgb(0x195257));
  }
  for (int i = 0; i < 36; i++)
    g.star((hash(i) + k) % 320, hash(i + 53) % 205, 0, gold);
  g.grad(203, 37, rgb(0x267c87), ink);
  for (int i = 0; i < 42; i++)
    g.box((hash(i) + k * 2) % 320, 204 + hash(69 + i) % 36, 8, 1, i % 3 ? fog : ice);
  for (int i = 0; i <= 12; i++) {
    int a = ledgeX(i) - cam, h = ledgeY(i), w = span(i);
    if (a > 320 || a + w < 0)
      continue;
    g.box(a, h, w, 74, rgb(0x112d3b));
    g.box(a, h, w, 9, rgb(0x389753));
    g.box(a, h, w, 4, lime);
    for (int j = 0; j < w - 5; j += 8) {
      int n = hash(i + j) % 18;
      g.box(a + j, h + 7, 4, n, rgb(0x23604b));
      g.box(a + j, h - n / 4, 2, n / 4, lime);
    }
    if (i == 12) {
      g.panel(a + 48, h - 45, 28, 45, ice);
      g.panel(a + 52, h - 41, 20, 41, ink);
      g.star(a + 62, h - 25, 5, ice);
    } else if (i % 4 == 0) {
      g.box(a + 11, h - 32, 2, 32, white);
      g.box(a + 13, h - 32, 13, 8, i <= run.checkpoint ? ice : pink);
    }
    if (demo || !(run.gems & (1 << i)))
      g.star(a + w / 2, h - 34 + wave(k * 5, 3), 5, gold);
    if (i % 3 == 2 && i != 8 && (demo || !(run.stomped & (1 << i)))) {
      int ex = beetle(i) - cam;
      g.panel(ex - 8, h - 13, 16, 12, pink);
      g.box(ex - 5, h - 9, 10, 4, ink);
      g.dot(ex, h - 8, white);
    }
  }
  if (demo)
    ranger(g, 104, 116 + wave(k * 5, 22), true, k % 8 > 4);
  else {
    if (!inv || t % 4 < 2)
      ranger(g, run.px / 4 - cam, run.py / 4, run.vx >= 0, (t % 6 < 3) && run.vx);
    hud(g, "GROVE", lime);
    g.bar(0, 21, 320, 3, run.px, 5408, lime);
    g.panel(8, 217, 75, 16, ink);
    g.text(13, 222, "DASH", ice);
    g.bar(40, 223, 37, 5, 27 - run.cool, 27, ice);
  }
}

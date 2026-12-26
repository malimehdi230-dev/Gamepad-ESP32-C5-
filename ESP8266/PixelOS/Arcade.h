#pragma once
#include "Ink.h"
namespace px {
const char *const titles[] = {"COIL",       "STAR DRIFT", "NIGHT RUN", "PULSE",     "SHATTER",
                              "ORBIT RAID", "SKY HOP",    "DUNE DASH", "LABYRINTH", "CORE ZERO",
                              "HIGH RISE",  "RUSH HOUR",  "ECHO",      "404"};
const char *const tips[] = {"TURN / EAT PIXELS",   "DODGE THE ROCKS",    "STEER / A BOOST",
                            "UP-DOWN / FIRST 5",   "MOVE / A SERVE",     "MOVE / HOLD A FIRE",
                            "TAP A TO FLAP",       "A JUMP / DOWN DUCK", "REACH THE FLAG",
                            "DODGE / HOLD A FIRE", "A DROP / 25 FLOORS", "UP / CROSS 4 TIMES",
                            "COPY THE ARROWS",     "CATCH 4 / MISS 0"};
struct Point {
  int x, y;
};
struct Obj {
  int x, y, dx, dy;
  bool live;
};
struct Input {
  int x, y, held, hit;
};
struct Cartridge {
  int id, tick, score, result, x, y, vx, vy, n, level, hp, cool, shield, dir, queued, interval,
      goal;
  int bx, by, dx, dy, op, enemy;
  Point body[390];
  Byte world[13][31];
  Obj unit[18], shots[9], debris[16];
  void init(int game) {
    __builtin_memset(this, 0, sizeof(*this));
    id = game;
    hp = 3;
    x = 60;
    y = 48;
    interval = 0;
    switch (id) {
    case 0:
      n = 5;
      for (int i = 0; i < n; i++)
        body[i] = {14 - i, 6};
      fruit();
      break;
    case 1:
      x = 20;
      y = 33;
      break;
    case 2:
      x = 64;
      break;
    case 3:
      y = op = 36;
      serve(1);
      break;
    case 4:
      x = 64;
      bricks();
      break;
    case 5:
    case 9:
      x = 64;
      y = 56;
      enemy = 36;
      break;
    case 6:
      y = 340;
      break;
    case 7:
      y = 550;
      break;
    case 8:
      maze();
      break;
    case 10:
      body[0] = {38, 52};
      break;
    case 11:
      x = 64;
      y = 0;
      break;
    case 12:
      n = 3;
      interval = -20;
      for (int j = 0; j < n; ++j)
        body[j].x = dice(4);
      break;
    case 13:
      x = 64;
      break;
    }
  }
  void fruit() {
    int k = dice(390 - n);
    for (int j = 0; j < 13; j++)
      for (int i = 0; i < 30; i++) {
        bool used = false;
        for (int l = 0; l < n; l++)
          if (body[l].x == i && body[l].y == j)
            used = true;
        if (!used && k-- == 0) {
          bx = i;
          by = j;
          return;
        }
      }
  }
  void serve(int facing) {
    bx = 64;
    by = 36;
    dx = facing * 2;
    dy = dice(2) ? 1 : -1;
    cool = 20;
  }
  void bricks() {
    n = 0;
    for (int j = 0; j < 4; j++)
      for (int i = 0; i < 10; i++) {
        world[j][i] = ((i + j + level) % 6 != 0);
        n += world[j][i];
      }
    cool = 1;
  }
  void maze() {
    // Iterative depth-first carving ensures every chamber has a route.
    for (auto &row : world)
      for (auto &c : row)
        c = 1;
    int k = 1;
    body[0] = {1, 1};
    world[1][1] = 0;
    while (k) {
      Point p = body[k - 1], choices[4];
      int count = 0;
      for (Point d : steps) {
        int a = p.x + d.x * 2, b = p.y + d.y * 2;
        if (a > 0 && b > 0 && a < 30 && b < 12 && world[b][a])
          choices[count++] = {a, b};
      }
      if (!count) {
        k--;
        continue;
      }
      Point q = choices[dice(count)];
      world[q.y][q.x] = 0;
      world[(p.y + q.y) / 2][(p.x + q.x) / 2] = 0;
      body[k++] = q;
    }
    x = y = 1;
    goal = tick + 1800;
  }
  static constexpr Point steps[4] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};
  void spark(int a, int b) {
    for (int i = 0; i < 6; i++) {
      Obj &p = debris[(tick + i) % 16];
      p = {a, b, dice(5) - 2, dice(5) - 2, true};
    }
  }
  void damage() {
    if (shield)
      return;
    shield = 38;
    spark(x, y);
    if (--hp <= 0)
      result = -1;
  }
  void top() {
    text(1, 1, titles[id]);
    num(69, 1, score, 1, 1, 5);
    if (id == 3) {
      num(107, 1, level);
      text(114, 1, "/");
      num(121, 1, opponent);
    } else if (id == 8)
      num(112, 1, high(0, (goal - tick + 29) / 30), 1, 1, 2);
    else if (id == 1 || id == 4 || id == 5 || id == 9 || id == 11 || id == 13) {
      for (int j = 0; j < 3; j++)
        if (j < hp)
          box(106 + 7 * j, 2, 5, 5);
        else
          frame(106 + 7 * j, 2, 5, 5);
    } else {
      for (int i = 0; i < 3; i++)
        line(107 + 6 * i, 7, 110 + 6 * i, 2);
    }
    box(0, 9, 128, 1);
  }
  int opponent;
  // Each successful drop becomes the only support for the next floor.
  void stack(bool tap) {
    int width = body[n].y;
    int speed = 2 + n / 5;
    x = wave(tick * speed, 128 - width);
    if (tap) {
      int lo = high(body[n].x, x), hi = low(body[n].x, x) + width;
      if (lo >= hi) {
        result = -1;
        return;
      }
      bool perfect = mag(body[n].x - x) <= 2;
      if (perfect) {
        lo = body[n].x;
        hi = lo + width;
        spark(lo + width / 2, 20);
        level++;
      } else
        level = 0;
      score += 10 + hi - lo + 25 * level;
      body[++n] = {lo, hi - lo};
      if (n == 25)
        result = 1;
    }
    int floor = 59 - 5 * low(n, 8);
    for (int j = n; j >= high(0, n - 8); --j) {
      int row = floor + 5 * (n - j);
      box(body[j].x, row, body[j].y, 4);
      for (int i = 3; i < body[j].y - 1; i += 6)
        box(body[j].x + i, row + 1, 2, 2, 0);
    }
    if (!tap) {
      frame(x, floor - 6, width, 5);
      if (mag(body[n].x - x) <= 2)
        box(x, floor - 6, width, 5);
    }
    if (level && n < 7)
      mid(12, "PERFECT");
  }

  // Five traffic lanes. Rows zero and six are safe.
  void crossing(int u, int v) {
    if (!u && !v)
      cool = 0;
    else if (!cool) {
      if (v)
        y = clampi(y - v, 0, 6);
      else
        x = clampi(x + 8 * u, 4, 124);
      cool = 6;
    } else
      --cool;
    if (y == 6) {
      score += 100 + high(0, 300 - interval);
      interval = 0;
      if (++level == 4)
        result = 1;
      spark(x, 14);
      x = 64;
      y = 0;
      cool = 9;
    }
    interval++;
    for (int j = 0; j < 16; ++j) {
      box(j * 8, 11, 4, 2);
      box(j * 8 + 4, 13, 4, 2);
      box(j * 8, 56, 5, 1);
    }
    for (int row = 1; row <= 5; ++row) {
      int speed = 2 + (row * 2) % 5 + level;
      int gap = row % 2 ? 52 : 64;
      int shift = ((tick * speed / 4) + row * 31) % gap;
      if (row % 2)
        shift = gap - shift;
      int py = 60 - 8 * row;
      for (int pos = shift - gap; pos < 128; pos += gap) {
        int size = row == 3 ? 19 : 13;
        box(pos, py - 2, size, 5);
        box(pos + 3, py - 1, size - 6, 3, 0);
        box(pos + 2, py - 3, 2, 7);
        box(pos + size - 4, py - 3, 2, 7);
        if (y == row && x + 2 >= pos && x - 2 < pos + size && !shield) {
          spark(x, py);
          shield = 26;
          if (--hp <= 0)
            result = -1;
          y = 0;
          x = 64;
          cool = 8;
        }
      }
    }
    if (!shield || tick % 4 < 2) {
      int py = 60 - y * 8;
      box(x - 2, py - 2, 5, 5);
      box(x - 1, py - 1, 3, 1, 0);
      dot(x - 3, py + 2);
      dot(x + 3, py + 2);
    }
    for (int i = 0; i < level; i++)
      box(i * 7, 59, 5, 4);
  }

  // Watch the pulses, then repeat them. Return to neutral between taps.
  void echo(int u, int v) {
    int lit = -1;
    if (interval < n * 19) {
      if (interval >= 0 && interval % 19 < 13)
        lit = body[interval / 19].x;
      ++interval;
      queued = 1;
      mid(12, "WATCH");
    } else {
      mid(12, "REPEAT");
      int move = v ? (v > 0 ? 2 : 0) : u ? (u > 0 ? 1 : 3) : -1;
      if (move < 0)
        queued = 0;
      else if (!queued) {
        queued = 1;
        dir = move;
        cool = 7;
        if (move != body[level].x) {
          result = -1;
          return;
        }
        score += 10 * n;
        if (++level == n) {
          if (n == 12)
            result = 1;
          else {
            body[n++].x = dice(4);
            level = 0;
            interval = -24;
            cool = 0;
          }
        }
      }
      if (cool) {
        lit = dir;
        --cool;
      }
    }
    const int offs[4][2] = {{0, -1}, {1, 0}, {0, 1}, {-1, 0}};
    for (int i = 0; i < 4; ++i) {
      int dx1 = offs[i][0], dy1 = offs[i][1], cx = 64 + dx1 * 23, cy = 39 + dy1 * 12;
      frame(cx - 8, cy - 6, 17, 12);
      if (lit == i)
        box(cx - 7, cy - 5, 15, 10);
      for (int k = -3; k <= 3; k++) {
        int t = 2 - mag(k);
        dot(cx + t * dx1 + k * dy1, cy + t * dy1 + k * dx1, lit != i);
        dot(cx + (t - 1) * dx1 + k * dy1, cy + (t - 1) * dy1 + k * dx1, lit != i);
      }
    }
    for (int i = 0; i < n; i++) {
      if (i < level)
        box(64 - 5 * n + i * 10, 60, 7, 3);
      else
        frame(64 - 5 * n + i * 10, 60, 7, 3);
    }
  }
  void run(Input c) {
    if (result)
      return;
    tick++;
    if (shield)
      shield--;
    int u = mag(c.x) > 30 ? signum(c.x) : 0, v = mag(c.y) > 30 ? signum(c.y) : 0;
    int a = c.held & 1, tap = c.hit & 1;
    if (id == 0) {
      int nd = mag(c.x) > mag(c.y) ? (u > 0 ? 0 : 2) : (v > 0 ? 1 : 3);
      if ((u || v) && nd != (dir + 2) % 4)
        queued = nd;
      if (++interval >= high(2, 6 - score / 6)) {
        interval = 0;
        dir = queued;
        Point p = {body[0].x + steps[dir].x, body[0].y + steps[dir].y};
        bool eat = p.x == bx && p.y == by;
        if (p.x < 0 || p.x >= 30 || p.y < 0 || p.y >= 13)
          result = -1;
        for (int j = 0; j < n - !eat; j++)
          if (p.x == body[j].x && p.y == body[j].y)
            result = -1;
        if (!result) {
          if (eat) {
            score++;
            n++;
            spark(5 + 4 * bx, 13 + 4 * by);
            if (n == 390)
              result = 1;
          }
          for (int i = n - 1; i; i--)
            body[i] = body[i - 1];
          body[0] = p;
          // Recheck after growing so no new fruit appears inside the body.
          if (eat && n < 390)
            fruit();
        }
      }
      frame(2, 10, 124, 54);
      if (n < 390) {
        box(5 + bx * 4, 13 + by * 4, 3, 3);
        if (tick % 16 < 8)
          dot(6 + bx * 4, 14 + by * 4, 0);
      }
      for (int j = 0; j < n; j++) {
        int xx = 4 + 4 * body[j].x, yy = 12 + 4 * body[j].y;
        box(xx, yy, j ? 3 : 4, j ? 3 : 4);
        if (!j)
          dot(xx + 1 + steps[dir].x, yy + 1 + steps[dir].y, 0);
      }
    }
    if (id == 1) {
      stars(tick * 2);
      x = clampi(x + u * 2, 5, 117);
      y = clampi(y + v * 2, 15, 59);
      if (--interval <= 0) {
        interval = high(6, 17 - tick / 150);
        for (auto &p : unit)
          if (!p.live) {
            p = {132, 15 + dice(44), 2 + dice(2) + low(2, tick / 560), 2 + dice(4), true};
            break;
          }
      }
      for (auto &p : unit)
        if (p.live) {
          p.x -= p.dx;
          ring(p.x, p.y, p.dy);
          dot(p.x - 1, p.y - 1);
          line(p.x + p.dy + 2, p.y, p.x + p.dy + 6, p.y);
          if (p.x < -6) {
            p.live = false;
            score++;
          } else if (mag(p.x - x) < p.dy + 3 && mag(p.y - y) < p.dy + 3) {
            p.live = false;
            damage();
          }
        }
      if (shield % 4 < 2) {
        line(x - 4, y - 4, x + 5, y);
        line(x - 4, y + 4, x + 5, y);
        box(x - 3, y - 2, 3, 5);
        line(x - 5, y, x - 5 - tick % 4, y);
      }
    }
    if (id == 2) {
      int speed = 2 + (a ? 2 : 0) + low(2, tick / 500);
      interval += speed;
      score = interval / 10;
      x = clampi(x + u * 3, 34, 93);
      for (int i = 0; i < 2; i++) {
        int xx = 26 + i * 75;
        box(xx, 11, 2, 53);
        for (int j = 11; j < 64; j++)
          if (((j - interval) & 7) < 4)
            box(xx + (i ? 3 : -4), j, 3, 1);
      }
      for (int xx = 51; xx <= 77; xx += 25)
        for (int j = 12; j < 62; j++)
          if (((j - interval) & 15) < 6)
            dot(xx, j);
      for (int i = 0; i < 2; i++)
        for (int j = 0; j < 4; j++)
          sprite(i ? 110 : 6, ((j * 20 + interval) % 80), 1);
      if (interval >= goal) {
        goal = interval + 42;
        for (auto &p : unit)
          if (!p.live) {
            p = {39 + dice(3) * 25, 6, 0, 0, true};
            break;
          }
      }
      for (auto &p : unit)
        if (p.live) {
          p.y += speed;
          sprite(p.x - 4, p.y - 4, 2);
          box(p.x - 2, p.y - 1, 4, 2);
          if (p.y >= 70)
            p.live = false;
          if (mag(x - p.x) < 8 && mag(55 - p.y) < 8)
            result = -1;
        }
      sprite(x - 4, 51, 2);
      if (a) {
        line(x - 3, 60, x - 3, 63);
        line(x + 2, 60, x + 2, 63);
      }
    }
    if (id == 3) {
      y = clampi(y + v * 3, 17, 57);
      if (tick % 4 != 0)
        op = clampi(op + signum(by + wave(tick / 3, 11) - 6 - op), 17, 57);
      if (cool)
        cool--;
      else {
        bx += dx;
        by += dy;
        if (by <= 12 || by >= 61) {
          dy = -dy;
          by = clampi(by, 12, 61);
        }
        if ((dx < 0 && bx <= 7 && mag(by - y) <= 8) || (dx > 0 && bx >= 120 && mag(by - op) <= 8)) {
          int delta = by - (dx < 0 ? y : op);
          if (dx < 0)
            score++;
          dx = -dx;
          bx = clampi(bx, 8, 119);
          dy = clampi(delta / 2, -3, 3);
          if (!dy)
            dy = 1;
        }
        if (bx < 1 || bx > 126) {
          if (bx > 126) {
            level++;
            score += 10;
          } else
            opponent++;
          if (level >= 5 || opponent >= 5)
            result = level > opponent ? 1 : -1;
          serve(bx < 1 ? 1 : -1);
        }
      }
      for (int j = 12; j < 64; j += 4)
        box(63, j, 1, 2);
      box(3, y - 6, 3, 13);
      box(122, op - 6, 3, 13);
      box(bx - 1, by - 1, 3, 3);
    }
    if (id == 4) {
      x = clampi(x + u * 4, 10, 117);
      box(x - 10, 60, 21, 3);
      if (cool) {
        bx = x;
        by = 57;
        if (tap || a) {
          cool = 0;
          dx = dice(2) ? 1 : -1;
          dy = -1;
        }
      } else
        for (int step = 0; step < 2; step++) {
          bx += dx;
          by += dy;
          if (bx <= 1 || bx >= 126) {
            dx = -dx;
            bx = clampi(bx, 1, 126);
          }
          if (by <= 11) {
            dy = 1;
            by = 11;
          }
          if (by >= 13 && by < 37 && bx >= 4 && bx < 124) {
            int j = (by - 13) / 6, i = (bx - 4) / 12;
            if (world[j][i]) {
              world[j][i] = 0;
              dy = -dy;
              spark(bx, by);
              score += 5;
              if (--n == 0) {
                if (++level == 3)
                  result = 1;
                else
                  bricks();
                break;
              }
            }
          }
          if (by >= 59 && dy > 0 && mag(bx - x) <= 11) {
            dy = -1;
            if (bx != x)
              dx = signum(bx - x);
          }
          if (by > 64) {
            if (--hp <= 0)
              result = -1;
            cool = 1;
            break;
          }
        }
      for (int i = 0; i < 10; i++)
        for (int j = 0; j < 4; j++)
          if (world[j][i]) {
            int xx = 4 + i * 12, yy = 13 + j * 6;
            box(xx, yy, 11, 5);
            if (j % 2)
              box(xx + 2, yy + 2, 7, 1, 0);
          }
      box(bx - 1, by - 1, 3, 3);
      if (cool)
        mid(43, "A SERVE");
    }
    if (id == 5 || id == 9) {
      bool boss = id == 9;
      stars(tick / 2, 14);
      x = clampi(x + u * 3, 4, 123);
      y = clampi(y + v * 2, 40, 59);
      if (cool)
        cool--;
      if ((a || tap) && !cool) {
        for (auto &p : shots)
          if (!p.live) {
            p = {x, y - 4, 0, -3, true};
            cool = 5;
            break;
          }
      }
      if (shield % 4 < 2)
        sprite(x - 4, y - 4, 1);
      bx = 16 + wave(tick * 2, 95);
      by = 20 + wave(tick / 4, 4);
      if (boss) {
        sprite(bx - 8, by - 8, 9, 2);
        box(0, 10, enemy * 128 / 36, 1);
        if (tick % (enemy < 16 ? 23 : 32) == 1) {
          for (int i = -1; i <= 1; i++)
            for (auto &p : unit)
              if (!p.live) {
                p = {bx, by + 6, i, 2, true};
                break;
              }
        }
      } else if (--interval <= 0) {
        for (auto &p : unit)
          if (!p.live) {
            p = {7 + dice(113), 11, dice(3) - 1, 1, true};
            break;
          }
        interval = high(8, 21 - score / 40);
      }
      for (auto &p : shots)
        if (p.live) {
          p.y += p.dy;
          box(p.x, p.y, 1, 3);
          if (p.y <= 10)
            p.live = false;
          if (boss && p.live && mag(p.x - bx) <= 9 && mag(p.y - by) <= 9) {
            p.live = false;
            spark(p.x, p.y);
            score += 5;
            if (--enemy == 0) {
              score += 100;
              result = 1;
            }
          }
        }
      for (auto &p : unit)
        if (p.live) {
          p.x += p.dx;
          if (boss || tick % 2 == 0 || score > 200)
            p.y += p.dy;
          if (p.x < 5 || p.x > 122) {
            p.dx = -p.dx;
            p.x = clampi(p.x, 5, 122);
          }
          if (boss)
            box(p.x - 1, p.y - 1, 3, 3);
          else {
            sprite(p.x - 4, p.y - 4, 5);
            for (auto &s : shots)
              if (s.live && mag(s.x - p.x) < 5 && mag(s.y - p.y) < 6) {
                s.live = false;
                p.live = false;
                score += 10;
                spark(p.x, p.y);
                break;
              }
          }
          if (!p.live)
            continue;
          if (mag(p.x - x) < (boss ? 5 : 7) && mag(p.y - y) < (boss ? 5 : 7)) {
            damage();
            p.live = false;
          }
          if (p.y > 66) {
            p.live = false;
            if (!boss)
              damage();
          }
        }
    }
    if (id == 6) {
      stars(tick / 3, 12);
      if (!level && !tap) {
        sprite(24, 30 + wave(tick / 3, 3), 6);
        text(44, 32, "TAP A");
        top();
        return;
      }
      level = 1;
      if (tap)
        vy = -22;
      vy = low(30, vy + 3);
      y += vy;
      if (y < 135 || y > 595)
        result = -1;
      if (--interval <= 0) {
        interval = 33;
        for (auto &p : unit)
          if (!p.live) {
            p = {128, 25 + dice(23), 0, 0, true};
            break;
          }
      }
      for (auto &p : unit)
        if (p.live) {
          p.x -= 2;
          int gap = high(10, 14 - score / 6);
          box(p.x, 10, 8, p.y - gap - 10);
          box(p.x, p.y + gap, 8, 64 - p.y - gap);
          box(p.x - 2, p.y - gap - 2, 12, 2);
          box(p.x - 2, p.y + gap, 12, 2);
          if (p.x < 32 && p.x > 12 && mag(y / 10 - p.y) > gap - 4)
            result = -1;
          if (p.x == 12)
            score++;
          if (p.x < -12)
            p.live = false;
        }
      sprite(24, y / 10 - 4, 6);
      if (vy < 0)
        line(21, y / 10, 26, y / 10 - 4);
    }
    if (id == 7) {
      if (y == 550 && tap)
        vy = -37;
      vy += 3;
      y += vy;
      if (y >= 550) {
        vy = 0;
        y = 550;
      }
      bool duck = v > 0 && y == 550;
      int s = tick > 800 ? 4 : tick > 360 ? 3 : 2;
      for (int i = 0; i < 6; i++) {
        int xx = (i * 27 - tick / 2) % 162;
        if (xx < 0)
          xx += 162;
        line(xx, 49, xx + 9, 42);
        line(xx + 9, 42, xx + 18, 49);
      }
      ring(94, 23, 7);
      box(0, 60, 128, 1);
      for (int j = 0; j < 10; j++)
        dot((j * 13 - tick * s) & 127, 62);
      if (--interval <= 0) {
        interval = high(32, 92 / s) + dice(10);
        for (auto &p : unit)
          if (!p.live) {
            p = {130, 0, dice(3) == 0, 0, true};
            break;
          }
      }
      for (auto &p : unit)
        if (p.live) {
          p.x -= s;
          if (p.dx) {
            sprite(p.x, 46, 5);
          } else {
            box(p.x, 51, 6, 9);
            box(p.x + 2, 49, 2, 2);
          }
          if (p.x < 22 && p.x > 8 && (p.dx ? (!duck && y / 10 + 4 >= 46) : y / 10 + 4 >= 51))
            result = -1;
          if (p.x < 0) {
            p.live = false;
            score++;
          }
        }
      if (duck)
        box(14, 56, 10, 4);
      else {
        sprite(14, y / 10 - 4, 7);
        if (tick % 6 < 3)
          box(16, y / 10 + 3, 2, 2);
      }
    }
    if (id == 8) {
      if (!u && !v)
        cool = 0;
      else if (cool)
        cool--;
      else {
        int a = x + (mag(c.x) >= mag(c.y) ? u : 0), b = y + (mag(c.y) > mag(c.x) ? v : 0);
        if (!world[b][a]) {
          x = a;
          y = b;
          cool = 2;
        }
      }
      if (x == 29 && y == 11) {
        score += high(1, (goal - tick) / 3);
        if (++level == 3)
          result = 1;
        else
          maze();
      }
      if (tick >= goal)
        result = -1;
      for (int j = 0; j < 13; j++)
        for (int i = 0; i < 31; i++)
          if (world[j][i])
            box(2 + i * 4, 11 + j * 4, 4, 4);
      frame(2 + x * 4, 11 + y * 4, 4, 4);
      if (tick % 12 < 6)
        box(118, 55, 4, 4);
    }
    if (id == 10)
      stack(tap);
    if (id == 11)
      crossing(u, v);
    if (id == 12)
      echo(u, v);
    if (id == 13) {
      x = clampi(x + u * 4, 6, 121);
      box(x - 6, 60, 13, 2);
      if (tick % 17 == 1)
        for (auto &p : unit)
          if (!p.live) {
            p = {6 + dice(115), 11, dice(3) ? 4 : 0, 0, true};
            break;
          }
      for (auto &p : unit)
        if (p.live) {
          p.y += tick > 500 ? 2 : 1;
          num(p.x - 2, p.y, p.dx);
          if (p.y >= 54) {
            bool hit = mag(x - p.x) < 9;
            p.live = false;
            if (hit != (p.dx == 4)) {
              if (--hp <= 0)
                result = -1;
            } else if (hit) {
              score += 4;
              spark(x, 55);
              if (score == 404)
                result = 1;
            }
          }
        }
    }
    for (auto &q : debris)
      if (q.live) {
        q.x += q.dx;
        q.y += q.dy;
        dot(q.x, q.y);
        if (tick % 9 == 0 || q.x < 0 || q.y < 10 || q.y > 63)
          q.live = false;
      }
    box(0, 0, 128, 10, 0);
    score = low(score, 99999);
    top();
  }
};
} // namespace px

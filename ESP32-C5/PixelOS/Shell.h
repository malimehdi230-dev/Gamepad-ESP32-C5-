#pragma once
#include "Arcade.h"
namespace px {
#if defined(ESP8266)
constexpr auto linkMode = "USB SERIAL", padLabel = "USB SERIAL", version = "V2.0 / ESP8266";
#elif defined(CONFIG_IDF_TARGET_ESP32S3)
constexpr auto linkMode = "BLUETOOTH", padLabel = "PIXEL404-S3", version = "V2.0 / ESP32-S3";
#else
constexpr auto linkMode = "BLUETOOTH", padLabel = "PIXEL404-C5", version = "V2.0 / ESP32-C5";
#endif
enum Page { BOOT, HOME, LIBRARY, PLAY, PAUSE, END, PAD, DUEL, SETUP, TEST, ABOUT };
struct Save {
  uint32_t magic = 0x4040101;
  int best[11] = {};
  int light = 2, dead = 18, flipX = 0, flipY = 0, swap = 0, secret = 0, profile = 0;
  // Preserve the original save prefix, including the secret cartridge.
  int extra[3] = {};
  int &recordFor(int id) { return id < 10 ? best[id] : id == 13 ? best[10] : extra[id - 10]; }
};
struct Console {
  Save save;
  Cartridge game{};
  Page screen = BOOT;
  int age = 0, time = 0, nav = 0, prev = 0, home = 0, cart = 0, opt = 0, slide = 0, combo = 0,
      toast = 0;
  int left = 0, right = 0, hand = 0, link = 0, hold = 0, rawX = 0, rawY = 0;
  bool dirty = false, recenter = false, connected = false, bleError = false, record = false,
       armed = false, noCenter = false;
  const char *modes[4] = {"ARCADE", "GAMEPAD", "AIR DUEL", "SETTINGS"};
  const char *taglines[4] = {"POCKET GAMES", linkMode, "HAND VS PAD", "SYSTEM"};
  const char *settings[8] = {"BRIGHT",  "DEAD ZONE", "FLIP X",     "FLIP Y",
                             "SWAP XY", "RECENTER",  "INPUT TEST", "ABOUT"};
  void go(Page p) {
    screen = p;
    age = 0;
    nav = 0;
    slide = 0;
    hold = 0;
    armed = false;
  }
  void header(const char *s, int i, int n) {
    box(0, 0, 128, 10);
    text(3, 1, s, 0);
    num(91, 1, i, 1, 0, 2);
    text(104, 1, "/", 0);
    num(113, 1, n, 1, 0, 2);
  }
  void slideIcon(int x, int y, int id) {
    frame(x, y, 33, 33);
    box(x + 2, y + 2, 29, 29);
    sprite(x + 5, y + 5 + wave(time / 5, 2) - 1, id, 3, 0);
  }
  void testPanel(Input c) {
    int jx = c.x * 15 / 100, jy = c.y * 15 / 100;
    frame(3, 15, 37, 37);
    box(20, 18, 1, 31);
    box(6, 33, 31, 1);
    box(18 + jx, 31 + jy, 5, 5);
    dot(20 + jx, 33 + jy, 0);
    const char *names[] = {"A", "B", "S", "X", "Y", "+", "-"};
    for (int i = 0; i < 7; i++) {
      int xx = 45 + 11 * i;
      bool down = c.held & (1 << i);
      if (down)
        box(xx, 16, 10, 12);
      else
        frame(xx, 16, 10, 12);
      text(xx + 3, 19, names[i], !down);
    }
    text(48, 33, "X");
    num(57, 33, rawX);
    text(86, 33, "Y");
    num(95, 33, rawY);
  }
  void launch() {
    seed ^= time + 1;
    if (!seed)
      seed = 404;
    game.init(cart);
    record = false;
    go(PLAY);
  }
  void next(Input c) {
    time = (time + 1) % 6000000;
    age = low(10000, age + 1);
    if (link)
      link--;
    if (toast)
      toast--;
    clear();
    c.hit = c.held & ~prev;
    prev = c.held;
    int move = mag(c.y) > 45 ? signum(c.y) : mag(c.x) > 45 ? signum(c.x) : 0;
    int d = move;
    if (move) {
      if (nav && nav < 12)
        d = 0;
      else if (nav && nav % 5 != 2)
        d = 0;
      nav = low(nav + 1, 10000);
      if (nav >= 9999)
        nav = 12;
    } else
      nav = 0;
    bool yes = c.hit & 1, back = c.hit & 2, push = c.hit & (4 | 32);
    if (c.y < -45 && d)
      d = -1;
    if (d)
      slide = d * 6;
    else
      slide = slide * 2 / 3;
    if (screen == BOOT) {
      stars(time, 34);
      int y = high(14, 35 - age * 2);
      box(10, y - 4, 108, 22, 0);
      mid(y, "PIXEL OS", 2);
      // Assemble the wordmark in alternating scanlines.
      if (age < 19)
        for (int j = 0; j < 14; j++)
          if ((j * 7) % 15 >= age - 3)
            box(11, y + j, 106, 1, 0);
      if (age >= 19) {
        for (int k = 0; k < 3; k++) {
          int r = (age + k * 7) % 21;
          dot(11 - r / 2, 20 + r);
          dot(116 + r / 2, 20 + r);
        }
      }
      box(15, 39, 98, 3, 0);
      box(16, 40, low(96, age * 2), 1);
      if (age > 15) {
        box(15, 46, 98, 13, 0);
        mid(49, "@The404Engineer");
      }
      if (age > 62 || yes)
        go(HOME);
    } else if (screen == HOME) {
      if (d) {
        home = (home + d + 4) % 4;
        combo = 0;
      }
      if (push) {
        if (++combo >= 4) {
          save.secret = 1;
          dirty = true;
          cart = 13;
          combo = 0;
          toast = 48;
          go(LIBRARY);
          return;
        }
      }
      if (back)
        combo = 0;
      header("PIXEL OS", home + 1, 4);
      int x = 43 + slide;
      slideIcon(3, 15, 10 + home);
      text(x, 21, modes[home]);
      text(x, 34, taglines[home]);
      for (int i = 0; i < 4; i++)
        if (i == home)
          box(4 + i * 9, 56, 7, 4);
        else
          frame(4 + i * 9, 56, 7, 4);
      text(51, 54, noCenter ? "CHECK STICK" : "A OPEN   < >");
      if (yes) {
        combo = 0;
        if (home == 0)
          go(LIBRARY);
        if (home == 1)
          go(PAD);
        if (home == 2) {
          left = right = link = hand = 0;
          go(DUEL);
        }
        if (home == 3)
          go(SETUP);
      }
    } else if (screen == LIBRARY) {
      int count = 13 + save.secret;
      if (d) {
        cart = (cart + count + d) % count;
        toast = 0;
      }
      header("ARCADE", cart + 1, count);
      slideIcon(3, 15, cart == 13 ? 13 : cart >= 10 ? cart + 4 : cart);
      text(44 + slide, 19, titles[cart]);
      text(44, 33, "BEST");
      num(77, 33, save.recordFor(cart));
      if (toast)
        mid(55, "404 UNLOCKED!");
      else
        mid(55, tips[cart]);
      if (back)
        go(HOME);
      else if (yes)
        launch();
    } else if (screen == PLAY) {
      if (push || back) {
        go(PAUSE);
        mid(26, "PAUSED", 2);
        return;
      }
      game.run(c);
      if (game.result) {
        record = game.score > save.recordFor(cart);
        if (record) {
          save.recordFor(cart) = game.score;
          dirty = true;
        }
        go(END);
      }
    } else if (screen == PAUSE) {
      stars(time);
      box(8, 9, 112, 47, 0);
      frame(8, 9, 112, 47);
      mid(15, "PAUSED", 2);
      mid(34, "A RESUME");
      mid(45, "B LEAVE");
      if (back)
        go(LIBRARY);
      else if (yes || push)
        go(PLAY);
    } else if (screen == END) {
      stars(time, 27);
      box(6, 4, 116, 57, 0);
      frame(6, 4, 116, 57);
      mid(10, game.result == 1 ? "CLEARED" : "GAME OVER", 2);
      text(21, 30, "SCORE");
      num(69, 30, game.score);
      if (record && age < 50) {
        for (int j = 0; j < 8; j++) {
          int k = (age + j * 5) % 12;
          int xx = j < 4 ? 18 : 108, yy = 39;
          int sx = (j % 4 == 0 || j % 4 == 3) ? -1 : 1, sy = (j % 4 < 2) ? -1 : 1;
          box(xx + sx * k, yy + sy * k, 2, 2);
        }
      }
      if (record && age % 18 < 14)
        mid(40, "+ NEW RECORD +");
      else if (!record)
        mid(40, titles[cart]);
      mid(51, "A RETRY   B LIST");
      if (age > 7) {
        if (back)
          go(LIBRARY);
        else if (yes)
          launch();
      }
    } else if (screen == PAD) {
      if (!(c.held & 7))
        armed = true;
      bool chord = (c.held & 3) == 3;
      if (chord && armed) {
        if (++hold >= 35) {
          go(HOME);
          return;
        }
      } else
        hold = 0;
      if (c.held & 4) {
        if (combo < 31 && ++combo == 30) {
          save.profile ^= 1;
          dirty = true;
        }
      } else
        combo = 0;
      header(bleError ? "BLE ERROR" : connected ? "LINKED" : padLabel, save.profile + 1, 2);
      testPanel(c);
      text(48, 45, save.profile ? "DIGITAL" : "ANALOG");
      if (hold)
        box(1, 56, hold * 126 / 35, 5);
      else
        mid(56, "A+B HOLD TO EXIT");
    } else if (screen == DUEL) {
      header("AIR DUEL", 1, 2);
      if (link) {
        text(6, 15, "HAND");
        text(88, 15, "STICK");
        num(12, 26, left, 3);
        num(97, 26, right, 3);
        mid(31, "VS");
        mid(54, left == 3    ? "HAND WINS"
                : right == 3 ? "STICK WINS"
                : hand       ? "TRACKING"
                             : "SHOW YOUR HAND");
      } else {
        sprite(4, 21, 12, 3);
        text(36, 21, "OPEN AIR DUEL");
        text(36, 33, "ON YOUR PC");
        mid(54, "USB LINK / B BACK");
      }
      if (back)
        go(HOME);
    } else if (screen == SETUP) {
      if (d)
        opt = (opt + d + 8) % 8;
      header("SETTINGS", opt + 1, 8);
      for (int i = -1; i <= 1; i++) {
        int j = (opt + 8 + i) % 8, yy = 31 + 13 * i + slide / 4;
        if (!i)
          box(1, yy - 2, 126, 11);
        text(5, yy, settings[j], i != 0);
        if (j == 0)
          num(103, yy, save.light + 1, 1, i != 0);
        if (j == 1)
          num(103, yy, save.dead, 1, i != 0);
        if (j >= 2 && j <= 4)
          text(98, yy,
               (j == 2   ? save.flipX
                : j == 3 ? save.flipY
                         : save.swap)
                   ? "ON"
                   : "OFF",
               i != 0);
        if (j > 4)
          text(108, yy, ">", i != 0);
      }
      mid(56, toast ? "CENTER SAMPLED" : "A CHANGE   B BACK");
      if (back)
        go(HOME);
      else if (yes) {
        if (opt == 0)
          save.light = (save.light + 1) % 4;
        if (opt == 1)
          save.dead = save.dead >= 30 ? 10 : save.dead + 4;
        if (opt == 2)
          save.flipX ^= 1;
        if (opt == 3)
          save.flipY ^= 1;
        if (opt == 4)
          save.swap ^= 1;
        if (opt == 5) {
          recenter = true;
          toast = 26;
        }
        if (opt == 6)
          go(TEST);
        if (opt == 7)
          go(ABOUT);
        if (opt < 5)
          dirty = true;
      }
    } else if (screen == TEST) {
      header("INPUT TEST", 1, 1);
      testPanel(c);
      text(48, 45, noCenter ? "CENTER?" : "RAW ADC");
      mid(56, "HOLD B TO RETURN");
      if (c.held & 2) {
        if (++hold > 26)
          go(SETUP);
      } else
        hold = 0;
    } else {
      stars(time, 24);
      box(8, 6, 112, 53, 0);
      mid(9, "PIXEL OS", 2);
      mid(29, version);
      mid(42, "@The404Engineer");
      mid(54, "B BACK");
      if (yes || back)
        go(SETUP);
    }
  }
};
} // namespace px

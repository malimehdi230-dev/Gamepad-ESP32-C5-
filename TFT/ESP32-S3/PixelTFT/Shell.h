static const char *title(int id) {
  const char *s[] = {"APEX RUN", "STARLANCE", "MOSSFALL", "PRISM GRID", "CINDER KEEP"};
  return s[id];
}
static C hue(int id) {
  const C c[] = {pink, ice, lime, violet, gold};
  return c[id];
}
static const char *label(int i) {
  const char *s[] = {"ARCADE", "GAMEPAD", "AIR DUEL", "SETUP"};
  return s[i];
}
void start() {
  t = score = inv = combo = flash = tip = 0;
  stage = 1;
  hp = save.hard ? 2 : 4;
  won = newBest = false;
  for (auto &p : dust)
    p.life = 0;
  screen = Playing;
  age = 0;
  sfx = 3;
  switch (game) {
  case 0:
    initRoad();
    break;
  case 1:
    initFlight();
    break;
  case 2:
    initForest();
    break;
  case 3:
    initPrism();
    break;
  case 4:
    initKeep();
    break;
  }
}
void go(Screen s) {
  screen = s;
  age = axis = repeat = 0;
  sfx = 2;
}
void update(Input in) {
  clock = (clock + 1) % 60000;
  age = lo(3000, age + 1);
  sfx = 0;
  x = in.x;
  y = in.y;
  keys = in.keys;
  pressed = keys & ~last;
  last = keys;
  int dir = hi(mag(x), mag(y)) < 49 ? 0 : mag(x) > mag(y) ? sign(x) : 2 * sign(y);
  navX = navY = 0;
  if (dir && (dir != axis || --repeat <= 0)) {
    repeat = dir == axis ? 4 : 10;
    if (mag(dir) == 1)
      navX = sign(dir);
    else
      navY = sign(dir);
  }
  axis = dir;
  if (screen == Shelf) {
    if (navY) {
      tab = (tab + navY + 4) % 4;
      age = 0;
      sfx = 1;
    }
    if (navX) {
      if (tab == 0) {
        game = (game + Count + navX) % Count;
        stage = 1;
      } else
        tab = (tab + 4 + navX) % 4;
      age = 0;
      sfx = 1;
    }
    if (pressed & B) {
      tab = 0;
      sfx = 1;
    }
    if (pressed & (A | Stick)) {
      if (tab == 2) {
        left = right = link = hand = 0;
      }
      go(tab == 0 ? Brief : tab == 1 ? Controller : tab == 2 ? Duel : Options);
    }
  } else if (screen == Brief) {
    if (pressed & B)
      go(Shelf);
    else if (pressed & (A | Stick))
      start();
  } else if (screen == Playing) {
    if (pressed & Stick) {
      go(Paused);
      return;
    }
    ++t;
    if (inv)
      --inv;
    if (flash)
      --flash;
    for (auto &p : dust)
      if (p.life > 0) {
        --p.life;
        p.x += p.vx;
        p.y += p.vy;
        p.vy += 3;
      }
    switch (game) {
    case 0:
      drive();
      break;
    case 1:
      fly();
      break;
    case 2:
      climb();
      break;
    case 3:
      puzzle();
      break;
    case 4:
      raid();
      break;
    }
  } else if (screen == Paused || screen == Result) {
    if (age < 5)
      return;
    if (pressed & B) {
      stage = 1;
      go(Shelf);
    } else if (pressed & (A | Stick)) {
      if (screen == Paused)
        go(Playing);
      else
        start();
    }
  } else if (screen == Options) {
    if (navY) {
      opt = (opt + navY + 7) % 7;
      sfx = 1;
    }
    if (pressed & B) {
      go(Shelf);
      dirty = true;
      return;
    }
    if (navX || (pressed & A)) {
      sfx = 2;
      int signum = navX ? navX : 1;
      switch (opt) {
      case 0:
        save.hard ^= 1;
        break;
      case 1:
        save.dead = 10 + (save.dead - 10 + 30 + signum * 5) % 30;
        break;
      case 2:
        save.swap ^= 1;
        break;
      case 3:
        save.flipX ^= 1;
        break;
      case 4:
        save.flipY ^= 1;
        break;
      case 5:
        if (!serialOnly)
          save.sound = (save.sound + signum + 5) % 5;
        break;
      case 6:
        recenter = true;
        break;
      }
    }
  } else if (screen == Controller) {
    if ((keys & 3) == 3) {
      if (++chord >= 75)
        padExit = true;
    } else
      chord = 0;
  } else if (screen == Duel) {
    if (link)
      --link;
    if (pressed & B)
      go(Shelf);
  }
}
void scene(Canvas &g, bool demo) {
  switch (game) {
  case 0:
    drawRoad(g, demo);
    break;
  case 1:
    drawFlight(g, demo);
    break;
  case 2:
    drawForest(g, demo);
    break;
  case 3:
    drawPrism(g, demo);
    break;
  case 4:
    drawKeep(g, demo);
    break;
  }
  if (!demo)
    particles(g);
}
void header(Canvas &g) {
  g.box(0, 0, 320, 30, ink);
  for (int i = 0; i < 4; i++) {
    int xx = 40 + 80 * i;
    g.center(xx, 11, label(i), tab == i ? white : fog);
    if (i == tab)
      g.box(xx - 26, 24, 52, 2, ice);
  }
}
void footer(Canvas &g, const char *first, const char *last) {
  g.box(0, 216, 320, 24, ink);
  g.box(8, 216, 304, 1, slate);
  g.text(10, 226, first, ice);
  g.text(310 - Canvas::width(last), 226, last, fog);
}
void shelf(Canvas &g) {
  if (tab == 0) {
    if (g.hits(30, 124)) {
      scene(g, true);
      // A short diagonal reveal when switching cartridges.
      if (age < 6)
        for (int j = hi(30, g.top); j < lo(152, g.end); j++) {
          int edge = age * 68 + (j - 100) / 2;
          g.box(edge, j, 380, 1, ink);
          g.box(edge - 3, j, 3, 1, hue(game));
        }
    }
    int offset = hi(0, 5 - age);
    g.panel(9, 39, 62, 15, ink);
    g.text(15, 43, "PIXEL OS", white);
    g.panel(245, 39, 66, 15, ink);
    g.text(251, 43, save.hard ? "EXPERT" : "STANDARD", hue(game));
    // Tinted ledge separates the live scene from the cartridge label.
    g.box(0, 152, 320, 64, ink);
    g.box(0, 152, 320, 2, hue(game));
    g.text(12 + offset * 2, 164, title(game), white, 2);
    g.text(246, 163, "BEST", fog);
    g.num(246, 175, save.record[game], hue(game), 1, 6);
    const char *kind[] = {"COASTAL RACING", "ORBITAL COMBAT", "FOREST PLATFORMER", "CIRCUIT PUZZLE",
                          "DUNGEON SURVIVAL"};
    g.text(12, 190, kind[game], hue(game));
    for (int j = 0; j < Count; j++)
      g.panel(203 + j * 22, 191, 18, 5, j == game ? hue(j) : slate);
    footer(g, "< > GAME   UP/DN TAB", "A  SELECT");
  } else {
    g.grad(0, 240, slate, ink);
    for (int i = 0; i < 55; i++)
      g.dot((clock + int(hash(i) % 320)) % 320, hash(i + 123) % 211, fog);
    if (tab == 1) {
      g.panel(109, 57, 102, 54, ice);
      g.panel(113, 61, 94, 46, ink);
      g.box(125, 81, 24, 6, white);
      g.box(134, 72, 6, 24, white);
      g.disc(179, 90, 5, gold);
      g.disc(192, 78, 5, pink);
    } else if (tab == 2) {
      g.box(101, 59, 6, 32, ice);
      g.box(213, 79, 6, 32, pink);
      g.disc(160 + wave(clock * 6, 44), 86 + wave(clock * 5, 21), 4, white);
    } else
      for (int j = 0; j < 3; j++) {
        g.box(112, 65 + 18 * j, 96, 3, fog);
        g.panel(152 + wave(clock * 2 + 72 * j, 31), 61 + 18 * j, 12, 11, ice);
      }
    g.center(160, 126, label(tab), white, 3);
    g.center(160, 168,
             tab == 1   ? (serialOnly ? "USB SERIAL TO WINDOWS" : "BLUETOOTH LE CONTROLLER")
             : tab == 2 ? "WEBCAM VS STICK ON PC"
                        : "DIFFICULTY AND CONTROLS",
             fog);
    footer(g, "B  ARCADE", "A  OPEN");
  }
  header(g);
}
void options(Canvas &g) {
  g.box(0, 0, 320, 240, ink);
  g.text(14, 12, "SETUP", ice, 2);
  const char *names[] = {"DIFFICULTY", "DEAD ZONE", "SWAP XY", "FLIP X",
                         "FLIP Y",     "SOUND",     "RECENTER"};
  int values[] = {save.hard, save.dead, save.swap, save.flipX, save.flipY, save.sound, 0};
  for (int j = 0; j < 7; j++) {
    int h = 44 + j * 22;
    if (j == opt)
      g.panel(9, h - 6, 198, 19, slate);
    g.text(16, h, names[j], j == opt ? ice : white);
    if (j == 1 || (j == 5 && !serialOnly))
      g.num(145, h, values[j], gold);
    else
      g.text(145, h,
             j == 0      ? (save.hard ? "EXPERT" : "STANDARD")
             : j == 6    ? "A"
             : j == 5    ? "OFF"
             : values[j] ? "ON"
                         : "OFF",
             gold);
  }
  g.panel(218, 47, 90, 89, slate);
  g.box(262, 51, 1, 80, fog);
  g.box(223, 91, 80, 1, fog);
  g.disc(263 + x / 3, 91 + y / 3, 5, ice);
  g.center(263, 149, stickFail ? "CHECK AXES" : "INPUT TEST", stickFail ? pink : white);
  for (int j = 0; j < 3; j++) {
    g.disc(236 + 27 * j, 175, 10, (keys & (1 << j)) ? gold : slate);
    g.center(236 + 27 * j, 172, j == 0 ? "A" : j == 1 ? "B" : "S", white);
  }
  footer(g, "A  CHANGE", "B  SAVE + BACK");
}
void render(Canvas g) {
  if (screen == Shelf) {
    shelf(g);
    return;
  }
  if (screen == Options) {
    options(g);
    return;
  }
  if (screen == Playing) {
    scene(g, false);
    return;
  }
  g.grad(0, 240, slate, ink);
  if (screen == Controller || screen == Duel) {
    bool pad = screen == Controller;
    g.center(160, 24, pad ? "GAMEPAD" : "AIR DUEL", white, 3);
    if (pad) {
      g.center(160, 72,
               serialOnly  ? "USB SERIAL"
               : error     ? "BLE ERROR"
               : connected ? "LINKED"
                           : "PAIRING",
               ice, 2);
      g.center(160, 103, serialOnly ? "G404 AT 115200" : padName, fog);
      g.disc(116, 152, 28, slate);
      g.disc(116 + x / 5, 152 + y / 5, 6, ice);
      for (int i = 0; i < 3; i++)
        g.disc(170 + i * 23, 153, 8, (keys & (1 << i)) ? gold : slate);
      g.bar(80, 198, 160, 3, chord, 75, pink);
      footer(g, "HOLD A+B TO EXIT", "");
    } else {
      g.center(160, 68, link ? "MATCH LIVE" : "START THE PC APP", link ? ice : gold);
      g.num(84, 109, left, ice, 5);
      g.num(207, 109, right, pink, 5);
      g.center(160, 120, ":", fog, 2);
      g.center(160, 170, link ? (hand ? "HAND SEEN" : "SHOW PALM") : "WAITING FOR SERIAL", white);
      footer(g, "A  SERVE", "B  BACK");
    }
    return;
  }
  C c = hue(game);
  g.center(160, 26, title(game), c, 2);
  if (screen == Brief) {
    const char *objectives[] = {"CLEAR 3 TIMED SECTORS", "BREAK 3 FLAGSHIPS",
                                "REACH 4 FOREST GATES", "POWER ALL TILES FROM THE STAR",
                                "SURVIVE 7 CHAMBERS"};
    const char *controls[][3] = {
        {"LEFT / RIGHT TO STEER", "HOLD A NITRO   B BRAKE", "GRAZE CARS AND TAKE BLUE ORBS"},
        {"MOVE IN TWO AXES", "HOLD A FIRE   B SHIELD", "CHAIN KILLS TO UPGRADE"},
        {"LEFT / RIGHT TO MOVE", "HOLD A JUMP   B DASH", "STOMP FOES OR DASH THROUGH"},
        {"MOVE TO SELECT A TILE", "A TURN RIGHT   B TURN LEFT", "CONNECT EVERY BRANCH IN TIME"},
        {"MOVE AND DODGE", "HOLD A AUTO AIM   B DASH", "PICK HEAL OR POWER EACH ROOM"}};
    g.center(160, 61, objectives[game], white);
    for (int i = 0; i < 3; i++)
      g.center(160, 98 + 24 * i, controls[game][i], i == 1 ? c : white);
    g.center(160, 188, "STICK CLICK TO PAUSE", fog);
    footer(g, "B  BACK", "A  PLAY");
  } else {
    g.center(160, 76, screen == Paused ? "PAUSED" : won ? "VICTORY" : "GAME OVER", white, 3);
    g.num(108, 124, score, c, 3, 6);
    g.center(160, 169,
             newBest            ? "NEW RECORD"
             : screen == Paused ? "TAKE A BREATHER"
                                : "RUN COMPLETE",
             gold);
    footer(g, "B  LIBRARY", screen == Paused ? "A  RESUME" : "A  RETRY");
  }
}

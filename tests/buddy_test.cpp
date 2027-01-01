// Tests for buddy.h. They run on a computer, without ESPHome: make test
#include "../buddy.h"
#include <functional>
#include <set>
#include <vector>

static int checks = 0, failures = 0;
#define CHECK(cond) check(cond, #cond, __LINE__)
static void check(bool ok, const char *what, int line, const std::string &detail = "") {
  checks++;
  if (ok) return;
  failures++;
  printf("FAIL buddy_test.cpp:%d: %s %s\n", line, what, detail.c_str());
}

// a fake screen that counts what is drawn outside of it
struct Color { uint8_t r, g, b; Color(int r, int g, int b) : r(r), g(g), b(b) {} };
struct Screen {
  int w, h, outside = 0;
  std::vector<int> px;
  Screen(int w, int h) : w(w), h(h), px(w * h) {}
  void filled_rectangle(int x, int y, int rw, int rh, Color c) {
    for (int j = y; j < y + rh; j++)
      for (int i = x; i < x + rw; i++)
        if (i >= 0 && j >= 0 && i < w && j < h) px[j * w + i] = c.r << 16 | c.g << 8 | c.b;
        else outside++;
  }
};
static std::vector<int> draw(const Stick &s) {
  Screen d(s.tall() ? 80 : 160, s.tall() ? 160 : 80);
  stick_draw<Color>(d, s);
  return d.px;
}

// what is on the screen: text, and the color of a pixel
struct View {
  std::vector<int> px;
  int w;
  View(const Stick &s) : px(draw(s)), w(s.tall() ? 80 : 160) {}
  int color(int x, int y) const { return px[y * w + x]; }
  std::string text(int x, int y, int len, int k = 1, int adv = 0) const {
    std::string out;
    for (int i = 0; i < len; i++, x += adv ? adv : 6 * k) {
      char found = '?';
      for (char c = 126; c >= 32; c--) {
        bool same = true;
        for (int col = 0; col < 5; col++)
          for (int r = 0; r < 7; r++) same &= (color(x + col * k, y + r * k) != 0) == (BUDDY_FONT[(c - 32) * 5 + col] >> r & 1);
        if (same) found = c;
      }
      out += found;
    }
    return out;
  }
};
enum { WHITE = 0xFFFFFF, YELLOW = 0xFFDC00, GREEN = 0x3CD26E, RED = 0xFF3C46, ORANGE = 0xE66E3C };

// a device that is on, with the clock synced and the first MQTT message received
struct Device : Stick {
  uint32_t t = 1000, epoch = 1800000000;
  Device(int sessions = 1) { step(t, epoch); state(sessions); }
  void state(int total, int run = 0, int wait = 0) { on_state(total, run, wait, epoch, n_ask < 0 ? 5 : n_ask, n_heart < 0 ? 5 : n_heart, n_done < 0 ? 5 : n_done); }
  void counters(int ask, int heart, int done) { on_state(total, run, wait, epoch, n_ask + ask, n_heart + heart, n_done + done); }
  void pass(float seconds) { for (int i = 0; i < seconds * 5; i++) step(t += 200, epoch); }
};

static void pets() {
  // the device saves the position of the pet, so this order can never change. New pets go at the end
  const char *const order[] = {"axolotl", "blob", "cactus", "capybara", "cat", "chonk", "dragon", "duck", "ghost", "goose", "mushroom", "octopus",
                               "owl", "penguin", "rabbit", "robot", "snail", "turtle", "alien", "bat", "bug", "crab", "frog", "sprout"};
  int i = 0;
  for (const char *name : order) { check(i < BUDDY_COUNT && !strcmp(BUDDIES[i].name, name), "pet changed position", __LINE__, name); i++; }

  std::set<std::string> names;
  for (int p = 0; p < BUDDY_COUNT; p++) {
    const std::string name = BUDDIES[p].name;
    check(names.insert(name).second, "repeated name", __LINE__, name);
    check(buddy_index(name.c_str()) == p, "buddy_index", __LINE__, name);
    for (int side = 0; side < 2; side++) {
      for (int m = 0; m < M_COUNT; m++) {
        Stick s;
        s.pet = p; s.ms = 1000; s.total = m != M_SLEEP; s.run = m == M_BUSY; s.wait = m == M_WAIT;
        if (m == M_PARTY || m == M_HEART) { s.flash = m; s.mood_until = 9000; }
        CHECK(s.mood() == m);
        const std::string where = name + " state " + std::to_string(m) + (side ? " portrait" : " landscape");
        int outside = 0;
        bool empty = false, moves = false, early = false;
        std::vector<int> first;
        for (s.tick = 0; s.tick < 240; s.tick++) {
          // the area of the pet on page 1
          Screen d(side ? 80 : 132, side ? 127 : 80);
          if (side) st_pet<Color>(d, s, 40, 50, 1); else st_pet<Color>(d, s, 66, 0, 2);
          outside += d.outside;
          empty |= std::count(d.px.begin(), d.px.end(), 0) == (long) d.px.size();
          if (s.tick == 0) first = d.px;
          moves |= d.px != first;
          early |= d.px != first && s.tick < BUDDIES[p].st[m].div;
        }
        check(outside == 0, "pet is cut", __LINE__, where);
        check(!empty, "empty frame", __LINE__, where);
        check(moves, "pet does not move", __LINE__, where);
        check(!early, "animation too fast", __LINE__, where);
      }
      Stick s;
      s.ms = 1000; s.set_pet(p);
      Screen d(side ? 80 : 132, side ? 127 : 80);
      st_name(d, s, side ? 40 : 66, side ? 108 : 70, Pal<Color>());
      check(d.outside == 0, "name is cut", __LINE__, name);
    }
  }
  CHECK(buddy_index("no such pet") == 0);
}

static void moods() {
  Device d(0);
  CHECK(d.mood() == M_SLEEP);
  d.state(1);
  CHECK(d.mood() == M_IDLE);
  d.state(2, 1);
  CHECK(d.mood() == M_BUSY);
  d.state(3, 1, 1);
  CHECK(d.mood() == M_WAIT);
}

static void alerts() {
  // a restart receives the retained message: old counters must not start an animation
  Stick boot;
  boot.step(1000, 0);
  boot.on_state(1, 1, 0, 0, 7, 8, 9);
  CHECK(boot.mood() == M_BUSY);
  CHECK(!boot.led());

  Device done;
  done.counters(0, 0, 1);
  CHECK(done.mood() == M_PARTY);
  done.pass(5.8);
  CHECK(done.mood() == M_PARTY);
  done.pass(0.2);
  CHECK(done.mood() == M_IDLE);

  Device heart;
  heart.counters(0, 1, 0);
  CHECK(heart.mood() == M_HEART);
  heart.pass(5);
  CHECK(heart.mood() == M_IDLE);

  // approval: back to the pet page, 6 seconds, 3 blinks
  Device ask;
  ask.state(1, 1);
  ask.button_a();
  CHECK(ask.page == PG_SESS);
  ask.counters(1, 0, 0);
  CHECK(ask.page == PG_PET);
  CHECK(ask.mood() == M_WAIT);
  int blinks = 0, lit = 0;
  for (bool was = ask.led(); ask.mood() == M_WAIT; was = ask.led()) { ask.pass(0.2); blinks += ask.led() && !was; lit += ask.led(); }
  CHECK(blinks == 3);
  CHECK(lit == 6);  // 0.4 s each
  CHECK(ask.t == 1000 + 6000);
  ask.pass(60);
  CHECK(ask.mood() == M_BUSY);
  CHECK(!ask.led());

  // question: stays on until it is answered, even over an animation
  Device question;
  question.state(1, 0, 1);
  question.counters(0, 0, 1);
  CHECK(question.mood() == M_WAIT);
  question.pass(600);
  CHECK(question.mood() == M_WAIT);
  blinks = 0;
  for (int i = 0; i < 50; i++) { question.pass(0.2); blinks += question.led(); }
  CHECK(blinks == 10);
  question.state(2, 1, 1);  // another session is working
  blinks = 0;
  for (int i = 0; i < 50; i++) { question.pass(0.2); blinks += question.led(); }
  CHECK(blinks == 10);
  question.state(1, 1, 0);
  question.pass(0.2);
  CHECK(question.mood() == M_BUSY);
  CHECK(!question.led());

  // the same message again changes nothing
  Device same;
  same.state(1);
  CHECK(same.mood() == M_IDLE);
}

static void clock_and_screen() {
  Device d(0);
  d.pass(59);
  CHECK(d.page == PG_PET);
  d.pass(2);
  CHECK(d.page == PG_CLOCK);
  CHECK(d.screen);
  d.pass(1800);
  CHECK(!d.screen);
  d.state(1, 1);
  d.pass(0.2);
  CHECK(d.screen);
  CHECK(d.page == PG_PET);

  Device open(1);
  open.pass(4000);
  CHECK(open.screen);
  CHECK(open.page == PG_PET);

  // a clock opened with button A stays, even when messages arrive
  Device opened(1);
  opened.button_a();
  opened.button_a();
  opened.state(1, 1);
  CHECK(opened.page == PG_CLOCK);

  Device no_clock(0);
  no_clock.show_clock = false;
  no_clock.pass(61);
  CHECK(no_clock.page == PG_PET);
  CHECK(no_clock.pages() == 2);

  Device always_on(0);
  always_on.keep_screen_on = true;
  always_on.pass(4000);
  CHECK(always_on.screen);

  // the computer was turned off with a session open
  Device gone(1);
  gone.state(1, 0, 1);
  gone.epoch += 43200;
  gone.pass(0.2);
  CHECK(gone.total == 1);
  gone.epoch += 1;
  gone.pass(0.2);
  CHECK(gone.total == 0);
  CHECK(gone.mood() == M_SLEEP);
}

static void buttons() {
  Device d;
  d.button_a();
  CHECK(d.page == PG_SESS);
  d.button_a();
  CHECK(d.page == PG_CLOCK);
  d.button_a();
  CHECK(d.page == PG_PET);
  d.show_clock = false;
  d.button_a();
  d.button_a();
  CHECK(d.page == PG_PET);

  // B: next pet and back to page 1. After the last one comes the first
  d.button_a();
  d.button_b();
  CHECK(d.pet == 1);
  CHECK(d.page == PG_PET);
  d.pet = BUDDY_COUNT - 1;
  d.button_b();
  CHECK(d.pet == 0);

  // with the screen off, the first press only wakes it
  Device off(0);
  off.pass(1801);
  CHECK(!off.screen);
  off.button_b();
  CHECK(off.screen);
  CHECK(off.pet == 0);
  off.pass(0.2);
  CHECK(off.screen);
}

static void pet_name() {
  for (int side = 0; side < 2; side++) {
    Device d;
    d.side = side;
    auto named = [&] { Stick s = d; s.name_until = s.ms; return draw(d) != draw(s); };
    CHECK(!named());
    d.button_b();
    CHECK(named());
    d.pass(2.8);
    CHECK(named());
    d.pass(0.2);
    CHECK(!named());
    d.set_pet(3);  // from Home Assistant
    CHECK(named());
  }
}

static void orientation() {
  for (int i = 0; i < 5; i++) CHECK(orientation_index(ORIENTATIONS[i]) == i);
  CHECK(orientation_index("nothing") == 0);

  Stick s;
  s.orient(2);
  CHECK(s.side == 2 && !s.auto_turn && !s.tall());
  s.orient(4);
  CHECK(s.side == 2 && s.auto_turn);  // auto starts from the current side

  const float G = 9.8;
  const float gravity[4][2] = {{-G, 0}, {0, G}, {G, 0}, {0, -G}};
  for (int side = 0; side < 4; side++) {
    Stick a;
    a.orient((side + 1) % 4);
    for (int i = 0; i < 4; i++) a.tilt(gravity[side][0], gravity[side][1]);
    CHECK(a.side == (side + 1) % 4);  // less than 1 s
    a.tilt(gravity[side][0], gravity[side][1]);
    CHECK(a.side == side);
  }
  Stick t;
  for (int i = 0; i < 50; i++) { t.tilt(0.5, 1); t.tilt(7, 7); }  // flat on the table, halfway
  for (int i = 0; i < 50; i++) t.tilt(0, 3);  // almost flat
  for (int i = 0; i < 50; i++) t.tilt(6, 7);  // almost halfway
  CHECK(t.side == 0);
  for (int i = 0; i < 20; i++) { t.tilt(0, G); t.tilt(0, G); t.tilt(-G, 0); }  // a quick move
  CHECK(t.side == 0);
  for (int i = 0; i < 4; i++) t.tilt(0, G);
  t.orient(4);  // starts counting again
  t.tilt(0, G);
  CHECK(t.side == 0);
}

static void usage() {
  Stick s;
  s.h5 = 62; s.d7 = 31; s.r5 = 2000; s.r7 = 3000;
  CHECK(s.use5() == 62);  // the clock has not synced
  s.now = 1999;
  CHECK(s.use5() == 62);
  s.now = 2000;  // the 5-hour window has reset
  CHECK(s.use5() == 0);
  CHECK(s.use7() == 31);
  s.r7 = 0;  // no reset time yet
  CHECK(s.use7() == 31);
  CHECK(st_pct(NAN) == 0);
  CHECK(st_pct(-3) == 0);
  CHECK(st_pct(41.5) == 42);
  CHECK(st_pct(250) == 100);
}

static void page_1() {
  Stick s;
  s.total = 1; s.h5 = 62; s.d7 = 31; s.r5 = 2000; s.now = 1000;
  Stick t = s;
  t.side = 1;
  CHECK(View(s).text(135, 11, 2, 2) == "62" && View(s).text(135, 41, 2, 2) == "31");
  CHECK(View(t).text(9, 142, 2, 2) == "62" && View(t).text(49, 142, 2, 2) == "31");
  s.now = t.now = 2000;  // the 5-hour window has reset
  CHECK(View(s).text(135, 11, 2, 2) == " 0" && View(s).text(135, 41, 2, 2) == "31");
  CHECK(View(t).text(9, 142, 2, 2) == " 0" && View(t).text(49, 142, 2, 2) == "31");

  const Pal<Color> p;
  auto rgb = [&](int n) { Color c = st_usage(p, n); return c.r << 16 | c.g << 8 | c.b; };
  CHECK(rgb(74) == WHITE && rgb(75) == YELLOW && rgb(89) == YELLOW && rgb(90) == RED);

  s.wait = t.wait = 1;  // "!!" blinks
  CHECK(View(s).text(135, 63, 2, 2) == "!!" && View(t).text(29, 30, 2, 2) == "!!");
  s.tick = t.tick = 2;
  CHECK(View(s).text(135, 63, 2, 2) == "  " && View(t).text(29, 30, 2, 2) == "  ");
}

static void page_2() {
  Stick s;
  s.page = PG_SESS; s.total = 3; s.run = 2; s.wait = 1; s.cost = 1.2; s.ctx = 42; s.model = "Opus 5.6 and a long name";
  Stick t = s;
  t.side = 1;
  View a(s), b(t);
  CHECK(a.text(4, 2, 1, 3) == "3" && a.text(58, 2, 1, 3) == "2" && a.text(112, 2, 1, 3) == "1");
  CHECK(a.text(4, 27, 5) == "total" && a.text(58, 27, 6) == "active" && a.text(112, 27, 7) == "waiting");
  CHECK(b.text(6, 8, 1, 2) == "3" && b.text(6, 32, 1, 2) == "2" && b.text(6, 56, 1, 2) == "1");
  CHECK(b.text(34, 14, 5) == "total" && b.text(34, 38, 6) == "active" && b.text(34, 62, 7) == "waiting");
  CHECK(a.text(4, 43, 17) == "Opus 5.6 and a lo" && b.text(4, 93, 12) == "Opus 5.6 and");
  CHECK(a.text(128, 43, 5) == "$1.20" && b.text(4, 106, 5) == "$1.20");
  CHECK(a.text(140, 58, 3) == "42%" && b.text(59, 124, 3) == "42%");
  // the context bar: 100 px wide, 70 px in portrait
  CHECK(a.color(27 + 41, 60) == ORANGE && a.color(27 + 42, 60) == 0);
  CHECK(b.color(5 + 28, 138) == ORANGE && b.color(5 + 29, 138) == 0);
  const int limits[][2] = {{69, ORANGE}, {70, YELLOW}, {84, YELLOW}, {85, RED}};
  for (auto &l : limits) { s.ctx = t.ctx = l[0]; CHECK(View(s).color(27, 60) == l[1] && View(t).color(5, 138) == l[1]); }
}

static void page_3() {
  Stick s;
  s.page = PG_CLOCK; s.now = 1; s.hour = 10; s.minute = 42; s.wday = 5; s.mday = 31; s.month = 12; s.bat = 87; s.temp = 48;
  Stick t = s;
  t.side = 1;
  View a(s), b(t);
  CHECK(a.text(10, 8, 5, 5, 28) == "10:42" && b.text(18, 16, 2, 4) == "10" && b.text(18, 54, 2, 4) == "42");
  CHECK(a.text(50, 51, 10) == "Thu 31 Dec" && b.text(10, 100, 10) == "Thu 31 Dec");
  CHECK(a.text(26, 66, 3) == "87%" && b.text(26, 132, 3) == "87%");
  CHECK(a.text(140, 66, 3) == "48C" && b.text(60, 132, 3) == "48C");
  CHECK(a.color(6, 67) == GREEN);
  s.bat = 20;
  CHECK(View(s).color(6, 67) == GREEN);
  s.bat = 19;
  CHECK(View(s).color(6, 67) == RED);
  s.tick = 5;
  CHECK(View(s).text(10, 8, 5, 5, 28) == "10 42");
  s.now = 0;
  CHECK(View(s).text(10, 8, 5, 5, 28) == "--:--");
  // the dots at the bottom show the page
  for (int page = PG_SESS; page <= PG_CLOCK; page++)
    for (int i = 0; i < 3; i++) {
      s.page = t.page = page;
      CHECK((View(s).color(70 + i * 8, 77) == WHITE) == (i == page) && (View(t).color(30 + i * 8, 157) == WHITE) == (i == page));
    }
}

static void offline() {
  Device d;
  d.state(2, 1, 1);
  d.h5 = 62;
  d.model = "Opus";
  const Device before = d;
  d.online = false;
  d.pass(10);
  CHECK(!d.offline() && d.mood() == M_WAIT);  // short drops do not count
  d.pass(0.2);
  CHECK(d.offline() && d.mood() == M_SLEEP);
  int lit = 0;
  for (int i = 0; i < 50; i++) { d.pass(0.2); lit += d.led(); }
  CHECK(lit == 0);

  const int at[PG_COUNT][2][2] = {{{134, 66}, {28, 30}}, {{134, 67}, {53, 104}}, {{69, 65}, {28, 114}}};
  for (int page = 0; page < PG_COUNT; page++)
    for (int side = 0; side < 2; side++) {
      const int x = at[page][side][0], y = at[page][side][1];
      Stick s = d, on = before;
      s.page = on.page = page; s.side = on.side = side;
      s.bat = on.bat = 100; s.temp = on.temp = 48; s.cost = on.cost = 99.99; s.hour = on.hour = 10;
      View v(s), o(on);
      // white letters on a red label with round corners
      std::string label;
      for (int i = 0; i < 3; i++)
        for (char c : std::string("OF"))
          for (int p = 0, same = 1; p < 35 && same; p++) {
            same = (v.color(x + 3 + i * 6 + p % 5, y + 2 + p / 5) == WHITE) == (BUDDY_FONT[(c - 32) * 5 + p % 5] >> (p / 5) & 1);
            if (p == 34 && same) label += c;
          }
      CHECK(label == "OFF");
      CHECK(v.color(x + 11, y) == RED && v.color(x, y + 5) == RED && v.color(x + 22, y + 5) == RED && v.color(x, y) != RED);
      // it does not cover anything from the page
      int covered = 0;
      for (int j = y; j < y + 11; j++) for (int i = x; i < x + 23; i++) covered += page != PG_PET && o.color(i, j) != 0;
      CHECK(covered == 0);
    }
  // the pet and the old values are gray: only the label has a color
  CHECK(View(d).text(135, 11, 2, 2) == "62");
  for (int page = PG_PET; page <= PG_SESS; page++)
    for (int side = 0; side < 2; side++) {
      Stick s = d;
      s.page = page; s.side = side;
      View v(s);
      int colored = 0;
      for (int i = 0; i < (int) v.px.size(); i++) {
        const int x = i % v.w - at[page][side][0], y = i / v.w - at[page][side][1], c = v.px[i];
        if (x < 0 || x > 22 || y < 0 || y > 10) colored += (c >> 16) != (c & 255) || c > 0x828282;
      }
      CHECK(colored == 0);
    }

  d.online = true;
  d.pass(0.2);
  CHECK(!d.offline() && d.mood() == M_WAIT);

  // turned on without a connection
  Stick boot;
  boot.online = false;
  boot.step(9000, 0);
  CHECK(!boot.offline());
  boot.step(11000, 0);
  CHECK(boot.offline());
}

static void limits() {
  // values at the limits, on every page and side: something is drawn, and nothing reads out of bounds (make test uses sanitizers)
  for (int page = 0; page < PG_COUNT; page++)
    for (int side = 0; side < 4; side++)
      for (int big = 0; big < 2; big++) {
        Stick s;
        s.page = page; s.side = side; s.pet = big ? BUDDY_COUNT + 50 : 0;  // saved by a version with more pets
        if (big) { s.total = s.run = s.wait = 1000; s.cost = 123456; s.ctx = s.h5 = s.d7 = s.bat = 100; s.temp = 99; s.now = 1; s.hour = 23; s.model = std::string(60, 'M'); }
        auto px = draw(s);
        CHECK(std::count(px.begin(), px.end(), 0) < (long) px.size());
      }
}

int main() {
  const std::pair<const char *, std::function<void()>> tests[] = {{"pets", pets}, {"moods", moods}, {"alerts", alerts}, {"clock and screen", clock_and_screen},
    {"buttons", buttons}, {"pet name", pet_name}, {"orientation", orientation}, {"usage", usage}, {"page 1", page_1}, {"page 2", page_2}, {"page 3", page_3}, {"offline", offline}, {"limits", limits}};
  for (auto &[name, run] : tests) {
    int before = failures;
    run();
    printf("%s %s\n", failures == before ? "ok  " : "FAIL", name);
  }
  printf("buddy.h: %d checks, %d failures\n", checks, failures);
  return failures > 0;
}

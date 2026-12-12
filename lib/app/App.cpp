#include "App.h"
#include <Wire.h>
#include "Settings.h"

using namespace cable;

static const char *const kMenu[] = {"1 Full test", "2 Shorts", "3 Wiring",
                                    "4 Resistance", "5 Flex"};

static String list(uint32_t mask)
{
  String s;
  for (int i = 0; i < kWires; ++i)
    if (mask & (1UL << i))
      s += String(i + 1) + " ";
  return s.length() ? s : String("-");
}

void App::begin()
{
  mux_.begin(); // первым делом выключить мультиплексоры
  Serial.setTxBufferSize(2048);
  Serial.begin(115200);
  Wire.begin(pins::kSda, pins::kScl);
  meter_.begin();
  display_.begin();
  buttons_.begin();
  storage_.load(expected_, cal_);
  delay(500);
  help();
}

void App::help()
{
  Serial.println("\n=== CABLE TESTER 24 ===");
  for (int i = 0; i < 5; ++i)
    Serial.println(kMenu[i]);
  Serial.println("l learn wiring   c calibrate   r reset memory");
  Serial.println("d probe (jumper test)   h a5 / h b17 hold channel");
  Serial.println("q stop   ? help");
  Serial.printf("ADS1115: %s, calibration: %s\n",
                meter_.hasAds() ? "found" : "NOT FOUND",
                cal_.valid ? "yes" : "no");
  display_.show("CABLE TESTER", kMenu[menu_]);
}

void App::loop()
{
  while (Serial.available())
  {
    const char c = Serial.read();
    if (c == '\n' || c == '\r')
    {
      if (input_.length())
        command(input_);
      input_ = "";
    }
    else if (input_.length() < 16)
    {
      input_ += c;
    }
  }
  buttons();
  if (mode_ == Mode::Flex)
    flexStep();
  else if (mode_ == Mode::Probe)
    probeStep();
}

void App::buttons()
{
  const Button b = buttons_.poll();
  if (b == Button::Back)
    stop();
  if (mode_ != Mode::Idle)
    return;
  if (b == Button::Next)
  {
    menu_ = (menu_ + 1) % 5;
    display_.show("MENU", kMenu[menu_]);
    Serial.println(kMenu[menu_]);
  }
  if (b == Button::Ok)
    run(menu_ + 1);
}

void App::command(String line)
{
  line.trim();
  line.toLowerCase();
  if (line == "q")
  {
    stop();
    return;
  }
  if (mode_ == Mode::Flex)
  {
    const int n = line.toInt();
    if (line == "0")
      focus_ = -1;
    else if (n >= 1 && n <= kWires && (monitored_ & (1UL << (n - 1))))
      focus_ = n - 1;
    else
    {
      Serial.println("flex: 0, wire number with good contact, or q");
      return;
    }
    Serial.printf("focus: %d\n", focus_ + 1);
    return;
  }
  if (mode_ != Mode::Idle)
    stop();
  mux_.off();
  if (line == "l")
    learn();
  else if (line == "c")
    calibrate();
  else if (line == "r")
  {
    storage_.clear();
    storage_.load(expected_, cal_);
    Serial.println("memory cleared, wiring 1:1");
  }
  else if (line == "d")
  {
    mode_ = Mode::Probe;
    for (int i = 0; i < kWires; ++i)
      last_.rows[i] = 0;
    Serial.println("PROBE: touch a jumper between any A and B contact");
  }
  else if (line.startsWith("h "))
    hold(line.substring(2));
  else if (line.length() == 1 && line[0] >= '1' && line[0] <= '5')
    run(line[0] - '0');
  else
    help();
}

void App::run(int item)
{
  if (item == 1)
    fullTest();
  else if (item == 2)
    shortTest();
  else if (item == 3)
    wiringTest();
  else if (item == 4)
    resistanceTest();
  else if (item == 5)
    startFlex();
}

void App::stop()
{
  if (mode_ == Mode::Flex)
  {
    Serial.println("\n--- FLEX SUMMARY ---");
    for (int i = 0; i < kWires; ++i)
    {
      const FlexStats &s = flex_.stats(i);
      if (s.count)
        Serial.printf("wire %2d INTERMITTENT: %lu events, max %lu us\n", i + 1,
                      (unsigned long)s.count, (unsigned long)s.maxUs);
    }
    Serial.printf("new shorts on wires: %s\n", list(shorted_).c_str());
  }
  mode_ = Mode::Idle;
  mux_.off();
  Serial.println("stopped");
}

void App::fullTest()
{
  display_.show("FULL TEST", "running...");
  Matrix m;
  const uint32_t unstable = scanner_.scanStable(m);
  const Report rep = analyze(m, expected_);
  String bad;
  int failed = 0;
  Serial.println("\nwire exp  actual B        status           R,ohm   short with A");
  for (int i = 0; i < kWires; ++i)
  {
    const WireResult &r = rep.wires[i];
    const char *status = statusName(r.status);
    float raw, ohm = 0;
    bool measured = false;
    if (r.status == Status::Ok && (unstable & (1UL << i)))
      status = "INTERMITTENT";
    else if (r.status == Status::Ok && meter_.hasAds())
    {
      measured = scanner_.measure(i, expected_.to[i], raw);
      if (measured)
      {
        ohm = relativeOhms(raw, cal_, i);
        if (cal_.valid && ohm > params::kHighOhm)
          status = "RESISTANCE HIGH";
      }
      else
      {
        status = "MEASURE ERROR";
      }
    }
    const String shortWith =
        r.status == Status::Short ? list(r.aGroup & ~(1UL << i)) : String("-");
    Serial.printf("%3d  B%-2d  %-15s %-16s %-7s %s\n", i + 1, expected_.to[i] + 1,
                  list(r.bGroup).c_str(), status,
                  measured ? String(ohm, 1).c_str() : "-", shortWith.c_str());
    if (String(status) != "OK")
    {
      ++failed;
      bad += String(i + 1) + " ";
    }
  }
  if (meter_.hasAds() && !cal_.valid)
    Serial.println("R is raw (includes MUX): run calibration 'c'");
  Serial.println(failed ? "RESULT: FAIL" : "RESULT: PASS");
  display_.show(failed ? "FAIL, wires:" : "PASS", bad);
}

void App::shortTest()
{
  Matrix m;
  scanner_.scan(m);
  const Report rep = analyze(m, expected_);
  uint32_t seen = 0;
  for (int i = 0; i < kWires; ++i)
  {
    const WireResult &r = rep.wires[i];
    if (r.status != Status::Short || (seen & (1UL << i)))
      continue;
    seen |= r.aGroup;
    Serial.printf("SHORT: A %s <-> B %s\n", list(r.aGroup).c_str(),
                  list(r.bGroup).c_str());
  }
  if (!seen)
    Serial.println("no shorts found");
  display_.show("SHORTS", list(seen));
}

void App::wiringTest()
{
  Matrix m;
  scanner_.scan(m);
  const Report rep = analyze(m, expected_);
  String bad;
  for (int i = 0; i < kWires; ++i)
  {
    Serial.printf("A%-2d -> B %-12s expected B%-2d %s\n", i + 1,
                  list(m.rows[i]).c_str(), expected_.to[i] + 1,
                  statusName(rep.wires[i].status));
    if (rep.wires[i].status != Status::Ok)
      bad += String(i + 1) + " ";
  }
  display_.show(bad.length() ? "WIRING ERRORS" : "WIRING OK", bad);
}

void App::resistanceTest()
{
  if (!meter_.hasAds())
  {
    Serial.println("ADS1115 not found");
    return;
  }
  Matrix m;
  scanner_.scan(m);
  const Report rep = analyze(m, expected_);
  for (int i = 0; i < kWires; ++i)
  {
    float raw;
    if (rep.wires[i].status != Status::Ok ||
        !scanner_.measure(i, expected_.to[i], raw))
    {
      Serial.printf("wire %2d  not measured (%s)\n", i + 1,
                    statusName(rep.wires[i].status));
      continue;
    }
    Serial.printf("wire %2d  %.2f ohm%s\n", i + 1, relativeOhms(raw, cal_, i),
                  cal_.valid ? " above reference" : " raw, with MUX");
  }
}

void App::calibrate()
{
  Serial.println("calibrating with the reference cable...");
  if (!meter_.hasAds())
  {
    Serial.println("ADS1115 not found");
    return;
  }
  Matrix m;
  const uint32_t unstable = scanner_.scanStable(m);
  if (unstable || !analyze(m, expected_).passed)
  {
    Serial.println("aborted: reference cable must pass the wiring test");
    return;
  }
  Calibration c;
  c.valid = true;
  for (int i = 0; i < kWires; ++i)
    if (!scanner_.measure(i, expected_.to[i], c.offset[i]))
    {
      Serial.printf("aborted: wire %d not measured\n", i + 1);
      return;
    }
  cal_ = c;
  Serial.println(storage_.saveCalibration(c) ? "saved" : "save failed");
}

void App::learn()
{
  Matrix m;
  const uint32_t unstable = scanner_.scanStable(m);
  Wiring w;
  uint32_t used = 0;
  for (int i = 0; i < kWires; ++i)
  {
    const uint32_t r = m.rows[i];
    if (unstable || !r || (r & (r - 1)) || (r & used))
    {
      Serial.println("aborted: cable has open, short or unstable contact");
      return;
    }
    used |= r;
    for (int b = 0; b < kWires; ++b)
      if (r == (1UL << b))
        w.to[i] = b;
  }
  expected_ = w;
  cal_.valid = false;
  Serial.println(storage_.saveWiring(w) ? "wiring saved, now calibrate" : "save failed");
}

// Держит один канал включённым для проверки мультиметром.
void App::hold(const String &arg)
{
  const int n = arg.substring(1).toInt();
  if ((arg[0] != 'a' && arg[0] != 'b') || n < 1 || n > kWires)
  {
    Serial.println("use: h a5 or h b17");
    return;
  }
  mux_.select(arg[0] == 'a' ? n - 1 : -1, arg[0] == 'b' ? n - 1 : -1);
  if (arg[0] == 'a')
    mux_.drive(true);
  Serial.printf("holding %c%d, q to stop\n", arg[0], n);
}

void App::probeStep()
{
  for (int a = 0; a < kWires; ++a)
  {
    const uint32_t r = scanner_.row(a);
    if (r != last_.rows[a])
      Serial.printf("A%d -> B %s\n", a + 1, list(r).c_str());
    last_.rows[a] = r;
  }
  mux_.off();
}

void App::startFlex()
{
  Matrix m;
  scanner_.scan(m);
  const Report rep = analyze(m, expected_);
  monitored_ = 0;
  for (int i = 0; i < kWires; ++i)
    if (rep.wires[i].status == Status::Ok)
      monitored_ |= 1UL << i;
  if (!monitored_)
  {
    Serial.println("no good wires to monitor");
    return;
  }
  flex_.reset();
  shorted_ = 0;
  shortRow_ = 0;
  focus_ = -1;
  periodShown_ = false;
  flexStartMs_ = millis();
  mode_ = Mode::Flex;
  Serial.printf("FLEX: monitoring %s\nnot monitored: %s\n",
                list(monitored_).c_str(), list(~monitored_ & kAllWires).c_str());
  Serial.println("type wire number to focus, 0 for all, q to stop");
  display_.show("FLEX TEST", "bend the cable");
}

void App::flexSample(int wire, bool connected)
{
  const FlexEvent e = flex_.update(wire, connected, micros());
  if (e == FlexEvent::Closed)
    Serial.printf("%8.3f s wire %d break #%lu\n",
                  (millis() - flexStartMs_) / 1000.0, wire + 1,
                  (unsigned long)flex_.stats(wire).count);
}

void App::flexStep()
{
  if (focus_ >= 0)
  { // одна жила без переключений
    mux_.select(focus_, expected_.to[focus_]);
    mux_.drive(true);
    delayMicroseconds(params::kSettleUs);
    for (int n = 0; n < 500; ++n)
      flexSample(focus_, meter_.connected());
    mux_.off();
    return;
  }
  const uint32_t t0 = micros();
  for (int i = 0; i < kWires; ++i)
    if (monitored_ & (1UL << i))
      flexSample(i, scanner_.probe(i, expected_.to[i]));

  // одна строка матрицы за проход: поиск замыканий без паузы
  const uint32_t extra = scanner_.row(shortRow_) & ~(1UL << expected_.to[shortRow_]);
  if (extra && !(shorted_ & (1UL << shortRow_)))
  {
    shorted_ |= 1UL << shortRow_;
    Serial.printf("SHORT: A%d -> B %s\n", shortRow_ + 1, list(extra).c_str());
  }
  shortRow_ = (shortRow_ + 1) % kWires;
  mux_.off();
  if (!periodShown_)
  {
    Serial.printf("scan period: %lu us\n", (unsigned long)(micros() - t0));
    periodShown_ = true;
  }
}

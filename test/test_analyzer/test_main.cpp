#include <unity.h>
#include "Analyzer.h"
#include "FlexMonitor.h"
#include "Resistance.h"

using namespace cable;

static Matrix good()
{
  Matrix m;
  for (uint8_t i = 0; i < kWires; ++i)
    m.rows[i] = 1UL << i;
  return m;
}

static Report run(const Matrix &m) { return analyze(m, straightWiring()); }

static void expect(const Report &r, int wire, Status s)
{
  TEST_ASSERT_EQUAL_INT((int)s, (int)r.wires[wire - 1].status);
}

void setUp() {}
void tearDown() {}

void test_good_cable()
{
  const Report r = run(good());
  TEST_ASSERT_TRUE(r.passed);
  for (int w = 1; w <= kWires; ++w)
    expect(r, w, Status::Ok);
}

void test_open()
{
  Matrix m = good();
  m.rows[23] = 0;
  const Report r = run(m);
  TEST_ASSERT_FALSE(r.passed);
  expect(r, 24, Status::Open);
  expect(r, 23, Status::Ok);
}

void test_swapped()
{
  Matrix m = good();
  m.rows[0] = 1UL << 1;
  m.rows[1] = 1UL << 0;
  const Report r = run(m);
  expect(r, 1, Status::Miswire);
  expect(r, 2, Status::Miswire);
}

void test_short()
{
  Matrix m = good();
  m.rows[15] = m.rows[16] = (1UL << 15) | (1UL << 16);
  const Report r = run(m);
  expect(r, 16, Status::Short);
  expect(r, 17, Status::Short);
  expect(r, 18, Status::Ok);
}

// Жила 1 замкнута на жилу 2 и оборвана дальше замыкания.
void test_short_with_break()
{
  Matrix m = good();
  m.rows[0] = 1UL << 1;
  const Report r = run(m);
  expect(r, 1, Status::Short);
  expect(r, 2, Status::Short);
}

void test_resistance()
{
  float ohm = 0;
  TEST_ASSERT_TRUE(computeOhms(1.0f, 0.5f, 100.0f, ohm));
  TEST_ASSERT_EQUAL_INT(200, (int)(ohm + 0.5f));
  TEST_ASSERT_FALSE(computeOhms(1.0f, 0.0f, 100.0f, ohm));
}

void test_flex()
{
  FlexMonitor f;
  f.update(0, true, 0);
  f.update(0, false, 100);
  f.update(0, false, 200);
  f.update(0, true, 400);
  TEST_ASSERT_EQUAL_INT(1, (int)f.stats(0).count);
  TEST_ASSERT_EQUAL_INT(300, (int)f.stats(0).maxUs);
}

static void runAll()
{
  UNITY_BEGIN();
  RUN_TEST(test_good_cable);
  RUN_TEST(test_open);
  RUN_TEST(test_swapped);
  RUN_TEST(test_short);
  RUN_TEST(test_short_with_break);
  RUN_TEST(test_resistance);
  RUN_TEST(test_flex);
  UNITY_END();
}

#ifdef ARDUINO
#include <Arduino.h>
void setup()
{
  delay(2000);
  runAll();
}
void loop() {}
#else
int main()
{
  runAll();
  return 0;
}
#endif

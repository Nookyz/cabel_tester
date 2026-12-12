#pragma once
#include "Analyzer.h"
#include "Buttons.h"
#include "Display.h"
#include "FlexMonitor.h"
#include "Scanner.h"
#include "Storage.h"

class App
{
public:
  App() : scanner_(mux_, meter_) {}
  void begin();
  void loop();

private:
  enum class Mode : uint8_t
  {
    Idle,
    Flex,
    Probe
  };

  void help();
  void command(String line);
  void buttons();
  void run(int item);
  void stop();

  void fullTest();
  void shortTest();
  void wiringTest();
  void resistanceTest();
  void calibrate();
  void learn();
  void hold(const String &arg);
  void startFlex();
  void flexStep();
  void flexSample(int wire, bool connected);
  void probeStep();

  MuxBank mux_;
  Meter meter_;
  Scanner scanner_;
  Storage storage_;
  Display display_;
  Buttons buttons_;
  cable::Wiring expected_;
  cable::Calibration cal_;
  cable::FlexMonitor flex_;
  cable::Matrix last_;
  Mode mode_ = Mode::Idle;
  String input_;
  int menu_ = 0;
  uint32_t monitored_ = 0, shorted_ = 0, flexStartMs_ = 0;
  int focus_ = -1, shortRow_ = 0;
  bool periodShown_ = false;
};

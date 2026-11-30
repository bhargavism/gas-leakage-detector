#include <cassert>
#include <iostream>
#include <sstream>
#include <string>

// Lightweight mock of the Arduino API to exercise the actual sketch on a PC.
constexpr int A0 = 14, INPUT = 0, OUTPUT = 1, LOW = 0, HIGH = 1;
int inputValue = 0;
int pins[20] = {};
int modes[20] = {};
int activeFrequency = 0;
int lastDelay = 0;
struct SerialMock {
  std::ostringstream buffer;
  int baud = 0;
  void begin(int value) { baud = value; }
  template<class T> void print(const T& value) { buffer << value; }
  template<class T> void println(const T& value) { buffer << value << '\n'; }
} Serial;
void pinMode(int pin, int mode) { modes[pin] = mode; }
int analogRead(int pin) { assert(pin == A0); return inputValue; }
void digitalWrite(int pin, int value) { pins[pin] = value; }
void tone(int pin, int frequency) { assert(pin == 9); activeFrequency = frequency; }
void noTone(int pin) { assert(pin == 9); activeFrequency = 0; }
void delay(int ms) { lastDelay = ms; }
#include "../sketch.ino"

int main() {
  setup();
  assert(Serial.baud == 9600);
  assert(modes[7] == OUTPUT && modes[8] == OUTPUT && modes[9] == OUTPUT);
  struct Case { int input; bool warning; };
  const Case cases[] = {{0,false},{200,false},{399,false},{400,true},
                        {401,true},{800,true},{1023,true},{250,false}};
  for (const auto& c : cases) {
    inputValue = c.input;
    Serial.buffer.str("");
    Serial.buffer.clear();
    loop();
    assert(pins[7] == (c.warning ? LOW : HIGH));
    assert(pins[8] == (c.warning ? HIGH : LOW));
    assert(activeFrequency == (c.warning ? 1000 : 0));
    assert(lastDelay == 500);
    std::string expected = "Sensor Value: " + std::to_string(c.input) + " | " +
                           (c.warning ? "WARNING\n" : "NORMAL\n");
    assert(Serial.buffer.str() == expected);
    std::cout << "PASS: " << expected;
  }
  std::cout << "8/8 host tests passed.\n";
}

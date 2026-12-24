#pragma once

#include <array>
#include <cassert>
#include <deque>

constexpr int LOW = 0;
constexpr int HIGH = 1;
constexpr int OUTPUT = 1;
inline std::array<int, 32> pinModes{};
inline std::array<int, 32> digitalValues{};
inline std::array<int, 32> analogValues{};
inline unsigned long delayedMs = 0;

struct SerialMock {
    unsigned long baud = 0;
    std::deque<char> rx;
    void begin(unsigned long rate) { baud = rate; }
    int available() { return static_cast<int>(rx.size()); }
    int read() {
        if (rx.empty()) return -1;
        char c = rx.front();
        rx.pop_front();
        return static_cast<unsigned char>(c);
    }
};
inline SerialMock Serial;

inline void pinMode(int pin, int mode) { pinModes.at(pin) = mode; }
inline void digitalWrite(int pin, int value) { digitalValues.at(pin) = value; }
inline void analogWrite(int pin, int value) {
    assert(value >= 0 && value <= 255);
    analogValues.at(pin) = value;
}
inline void delay(unsigned long ms) { delayedMs += ms; }

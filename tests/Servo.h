#pragma once
// Test double, not the real Arduino Servo library.
struct Servo {
    int pin = -1;
    int pulse = 0;
    void attach(int p) { pin = p; }
    void writeMicroseconds(int us) { pulse = us; }
};

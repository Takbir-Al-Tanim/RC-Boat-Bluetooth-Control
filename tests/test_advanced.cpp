#include "ArduinoMock.h"
// Arduino IDE normally inserts prototypes for these sketch functions.
void moveForward();
void moveBackward();
void turnLeft();
void turnRight();
void stopMotors();
#include "../firmware/Advanced_RC_Boat/Advanced_RC_Boat.ino"
#include <iostream>

void send(char c) {
    Serial.rx.push_back(c);
    loop();
    assert(Serial.rx.empty());
}
void expect(int lpwm, int rpwm, int lf, int lb, int rf, int rb) {
    assert(analogValues[3] == lpwm && analogValues[11] == rpwm);
    assert(digitalValues[5] == lf && digitalValues[6] == lb);
    assert(digitalValues[9] == rf && digitalValues[10] == rb);
}
int main() {
    setup();
    assert(Serial.baud == 9600);
    assert(motorSpeed == 100);
    for (int pin : {3, 5, 6, 9, 10, 11}) assert(pinModes[pin] == OUTPUT);
    expect(0, 0, LOW, LOW, LOW, LOW);
    send('F');
    expect(100, 100, HIGH, LOW, HIGH, LOW);
    loop(); // Existing behavior: no timeout on silent serial link.
    expect(100, 100, HIGH, LOW, HIGH, LOW);
    const int speeds[]{100,120,140,160,180,200,220,240,240};
    for (int i=0; i<9; ++i) {
        int before = analogValues[3];
        send(static_cast<char>('1' + i));
        assert(motorSpeed == speeds[i]);
        assert(analogValues[3] == before); // stored, not immediately applied
        send('F');
        expect(speeds[i], speeds[i], HIGH, LOW, HIGH, LOW);
    }
    send('B');
    expect(240, 240, LOW, HIGH, LOW, HIGH);
    send('L');
    expect(120, 240, HIGH, LOW, HIGH, LOW);
    send('R');
    expect(240, 120, HIGH, LOW, HIGH, LOW);
    send('S');
    expect(0, 0, LOW, LOW, LOW, LOW);
    send('F');
    send('?');
    expect(0, 0, LOW, LOW, LOW, LOW);
    send('F');
    send('\r');
    expect(0, 0, LOW, LOW, LOW, LOW);
    std::cout << "Advanced mode: command and speed logic checks passed.\n";
}

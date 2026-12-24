#include "ArduinoMock.h"
#include "../firmware/Normal_RC_Boat/Normal_RC_Boat.ino"
#include <iostream>

void expect(int left, int right) {
    assert(escLeft.pulse == left);
    assert(escRight.pulse == right);
}
void send(char c, int left, int right) {
    Serial.rx.push_back(c);
    loop();
    assert(Serial.rx.empty());
    expect(left, right);
}

int main() {
    setup();
    assert(Serial.baud == 9600);
    assert(escLeft.pin == 9 && escRight.pin == 10);
    assert(delayedMs == 2000);
    expect(1500, 1500);
    send('F', 1700, 1700);
    loop(); // Document the existing no-timeout behavior, not a safety pass.
    expect(1700, 1700);
    send('B', 1300, 1300);
    send('L', 1300, 1700);
    send('R', 1700, 1300);
    send('S', 1500, 1500);
    send('F', 1700, 1700);
    send('?', 1500, 1500);
    send('F', 1700, 1700);
    send('\n', 1500, 1500);
    std::cout << "Normal mode: command logic checks passed.\n";
}

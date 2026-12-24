#include <Servo.h> // Library to control ESCs

// Define pins for ESCs
#define ESC_LEFT_PIN 9
#define ESC_RIGHT_PIN 10

// Initialize ESC objects
Servo escLeft;
Servo escRight;

// Define commands
char command;

void setup() {
 // Initialize serial communication for Bluetooth
 Serial.begin(9600);

    // Attach ESCs to Arduino pins
    escLeft.attach(ESC_LEFT_PIN);
    escRight.attach(ESC_RIGHT_PIN);

    // Arm the ESCs (send neutral signal for initialization)
    escLeft.writeMicroseconds(1500);
    escRight.writeMicroseconds(1500);
    delay(2000); // Wait for the ESCs to arm
}

void loop() {
 // Check if a command is received
 if (Serial.available()) {
   command = Serial.read(); // Read the command from Bluetooth

     // Process the command
     switch (command) {
       case 'F': // Forward
        escLeft.writeMicroseconds(1700); // Slightly forward throttle
        escRight.writeMicroseconds(1700);
        break;

      case 'B': // Backward
             escLeft.writeMicroseconds(1300); // Slightly reverse throttle
             escRight.writeMicroseconds(1300);
             break;

            case 'L': // Turn Left
             escLeft.writeMicroseconds(1300); // Left motor reverses
             escRight.writeMicroseconds(1700); // Right motor moves forward
             break;

            case 'R': // Turn Right
             escLeft.writeMicroseconds(1700); // Left motor moves forward
             escRight.writeMicroseconds(1300); // Right motor reverses
             break;

            case 'S': // Stop
             escLeft.writeMicroseconds(1500); // Neutral throttle
             escRight.writeMicroseconds(1500);
             break;

            default:
             // Invalid command, stop motors for safety
             escLeft.writeMicroseconds(1500);
             escRight.writeMicroseconds(1500);
             break;
        }
    }
}

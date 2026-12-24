// Define motor control pins
#define LEFT_MOTOR_FORWARD 5
#define LEFT_MOTOR_BACKWARD 6
#define RIGHT_MOTOR_FORWARD 9
#define RIGHT_MOTOR_BACKWARD 10

// Define motor enable pins (PWM)
#define LEFT_MOTOR_ENABLE 3
#define RIGHT_MOTOR_ENABLE 11

// Define commands
char command;
int motorSpeed = 100; // Initial speed set to the lowest value

void setup() {
 // Initialize serial communication for Bluetooth
 Serial.begin(9600);

    // Set motor control pins as output
    pinMode(LEFT_MOTOR_FORWARD, OUTPUT);
    pinMode(LEFT_MOTOR_BACKWARD, OUTPUT);
    pinMode(RIGHT_MOTOR_FORWARD, OUTPUT);
    pinMode(RIGHT_MOTOR_BACKWARD, OUTPUT);
    pinMode(LEFT_MOTOR_ENABLE, OUTPUT);
    pinMode(RIGHT_MOTOR_ENABLE, OUTPUT);

    // Stop the motors initially
    stopMotors();
}

void loop() {
 // Check if a command is received
 if (Serial.available()) {
   command = Serial.read(); // Read the command from Bluetooth

     // Process the command
     switch (command) {
       case '1': motorSpeed = 100; break; // Speed level 1
       case '2': motorSpeed = 120; break; // Speed level 2
       case '3': motorSpeed = 140; break; // Speed level 3
       case '4': motorSpeed = 160; break; // Speed level 4
       case '5': motorSpeed = 180; break; // Speed level 5
       case '6': motorSpeed = 200; break; // Speed level 6
       case '7': motorSpeed = 220; break; // Speed level 7
       case '8': motorSpeed = 240; break; // Speed level 8
       case '9': motorSpeed = 240; break; // Speed level 9 (max speed)

      case 'F': moveForward(); break; // Forward
      case 'B': moveBackward(); break; // Backward
      case 'L': turnLeft(); break; // Turn left
      case 'R': turnRight(); break; // Turn right
      case 'S': stopMotors(); break; // Stop

      default:
       // Invalid command, stop motors for safety
       stopMotors();
            break;
        }
    }
}

// Function to move forward
void moveForward() {
  analogWrite(LEFT_MOTOR_ENABLE, motorSpeed);
  analogWrite(RIGHT_MOTOR_ENABLE, motorSpeed);
  digitalWrite(LEFT_MOTOR_FORWARD, HIGH);
  digitalWrite(LEFT_MOTOR_BACKWARD, LOW);
  digitalWrite(RIGHT_MOTOR_FORWARD, HIGH);
  digitalWrite(RIGHT_MOTOR_BACKWARD, LOW);
}

// Function to move backward
void moveBackward() {
  analogWrite(LEFT_MOTOR_ENABLE, motorSpeed);
  analogWrite(RIGHT_MOTOR_ENABLE, motorSpeed);
  digitalWrite(LEFT_MOTOR_FORWARD, LOW);
  digitalWrite(LEFT_MOTOR_BACKWARD, HIGH);
  digitalWrite(RIGHT_MOTOR_FORWARD, LOW);
  digitalWrite(RIGHT_MOTOR_BACKWARD, HIGH);
}

// Function to turn left
void turnLeft() {
  analogWrite(LEFT_MOTOR_ENABLE, motorSpeed / 2); // Slower left motor
  analogWrite(RIGHT_MOTOR_ENABLE, motorSpeed); // Full speed right motor
  digitalWrite(LEFT_MOTOR_FORWARD, HIGH);
  digitalWrite(LEFT_MOTOR_BACKWARD, LOW);
  digitalWrite(RIGHT_MOTOR_FORWARD, HIGH);
  digitalWrite(RIGHT_MOTOR_BACKWARD, LOW);
}

// Function to turn right
void turnRight() {
  analogWrite(LEFT_MOTOR_ENABLE, motorSpeed); // Full speed left motor
  analogWrite(RIGHT_MOTOR_ENABLE, motorSpeed / 2); // Slower right motor
  digitalWrite(LEFT_MOTOR_FORWARD, HIGH);
  digitalWrite(LEFT_MOTOR_BACKWARD, LOW);
  digitalWrite(RIGHT_MOTOR_FORWARD, HIGH);
  digitalWrite(RIGHT_MOTOR_BACKWARD, LOW);
}
// Function to stop motors
void stopMotors() {
  analogWrite(LEFT_MOTOR_ENABLE, 0);
  analogWrite(RIGHT_MOTOR_ENABLE, 0);
  digitalWrite(LEFT_MOTOR_FORWARD, LOW);
  digitalWrite(LEFT_MOTOR_BACKWARD, LOW);
  digitalWrite(RIGHT_MOTOR_FORWARD, LOW);
  digitalWrite(RIGHT_MOTOR_BACKWARD, LOW);
}

/*
 * Bluetooth Remote-Controlled Rover
 * 
 * Built by: Dynamac Robotics Club — Embedded Systems Division
 * Controller: Arduino UNO
 * Wireless Module: HC-05 Bluetooth
 * Motor Driver: L298N
 * 
 * Description:
 * A 2-wheeled differential drive rover controlled wirelessly via Bluetooth.
 * Receives commands from a smartphone through HC-05 module and controls
 * two DC motors using L298N motor driver with PWM speed control.
 * 
 * Hardware Connections:
 * - HC-05: Uses Arduino hardware serial (D0/RX, D1/TX)
 * - L298N: IN1-IN4 for direction, ENA/ENB for speed (PWM)
 * - Motors: Left motor on ENA, Right motor on ENB
 * 
 * ⚠️  IMPORTANT: Disconnect HC-05 TX/RX from D0/D1 during code upload!
 */

// ========== PIN DEFINITIONS ==========
// L298N Motor Driver Pins
#define IN1 4    // Left motor direction control 1
#define IN2 5    // Left motor direction control 2
#define IN3 6    // Right motor direction control 1
#define IN4 7    // Right motor direction control 2
#define ENA 9    // Left motor PWM speed control (must be PWM pin)
#define ENB 10   // Right motor PWM speed control (must be PWM pin)

// HC-05 uses Arduino hardware serial
// RX → D0 (Arduino RX)
// TX → D1 (Arduino TX)

// ========== CONFIGURATION ==========
#define DEFAULT_SPEED 200    // Default PWM speed (0-255)
#define SLOW_SPEED 120       // Slow speed for precise movements
#define BAUD_RATE 9600       // Serial communication baud rate

// ========== GLOBAL VARIABLES ==========
int currentSpeed = DEFAULT_SPEED;  // Current motor speed
char command;                      // Received Bluetooth command

// ========== SETUP ==========
void setup() {
  // Initialize motor control pins as outputs
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  
  // Initialize serial communication for HC-05
  Serial.begin(BAUD_RATE);
  
  // Start with motors stopped
  stopMotors();
  
  // Startup indication
  Serial.println("=================================");
  Serial.println("Bluetooth Rover - READY");
  Serial.println("Dynamac Robotics Club");
  Serial.println("=================================");
  Serial.println("Waiting for Bluetooth commands...");
  Serial.println();
}

// ========== MAIN LOOP ==========
void loop() {
  // Check if data is available from Bluetooth
  if (Serial.available() > 0) {
    command = Serial.read();  // Read the incoming command
    
    // Echo received command to serial monitor
    Serial.print("Received: ");
    Serial.print(command);
    Serial.print(" → ");
    
    // Execute command
    executeCommand(command);
  }
}

// ========== COMMAND EXECUTION ==========
void executeCommand(char cmd) {
  switch (cmd) {
    case 'F':  // Forward - full speed
      currentSpeed = DEFAULT_SPEED;
      moveForward();
      Serial.println("Moving FORWARD (full speed)");
      break;
      
    case 'B':  // Backward - full speed
      currentSpeed = DEFAULT_SPEED;
      moveBackward();
      Serial.println("Moving BACKWARD (full speed)");
      break;
      
    case 'L':  // Turn Left
      currentSpeed = DEFAULT_SPEED;
      turnLeft();
      Serial.println("Turning LEFT");
      break;
      
    case 'R':  // Turn Right
      currentSpeed = DEFAULT_SPEED;
      turnRight();
      Serial.println("Turning RIGHT");
      break;
      
    case 'S':  // Stop
      stopMotors();
      Serial.println("STOPPED");
      break;
      
    case 'f':  // Forward - slow speed
      currentSpeed = SLOW_SPEED;
      moveForward();
      Serial.println("Moving forward (slow)");
      break;
      
    case 'b':  // Backward - slow speed
      currentSpeed = SLOW_SPEED;
      moveBackward();
      Serial.println("Moving backward (slow)");
      break;
      
    // Speed control: '0' to '9' maps to PWM 0-255
    case '0':
      currentSpeed = 0;
      Serial.println("Speed set to 0 (stopped)");
      stopMotors();
      break;
      
    case '1':
      currentSpeed = map(1, 0, 9, 0, 255);
      Serial.print("Speed set to level 1 (PWM: ");
      Serial.print(currentSpeed);
      Serial.println(")");
      break;
      
    case '2':
      currentSpeed = map(2, 0, 9, 0, 255);
      Serial.print("Speed set to level 2 (PWM: ");
      Serial.print(currentSpeed);
      Serial.println(")");
      break;
      
    case '3':
      currentSpeed = map(3, 0, 9, 0, 255);
      Serial.print("Speed set to level 3 (PWM: ");
      Serial.print(currentSpeed);
      Serial.println(")");
      break;
      
    case '4':
      currentSpeed = map(4, 0, 9, 0, 255);
      Serial.print("Speed set to level 4 (PWM: ");
      Serial.print(currentSpeed);
      Serial.println(")");
      break;
      
    case '5':
      currentSpeed = map(5, 0, 9, 0, 255);
      Serial.print("Speed set to level 5 (PWM: ");
      Serial.print(currentSpeed);
      Serial.println(")");
      break;
      
    case '6':
      currentSpeed = map(6, 0, 9, 0, 255);
      Serial.print("Speed set to level 6 (PWM: ");
      Serial.print(currentSpeed);
      Serial.println(")");
      break;
      
    case '7':
      currentSpeed = map(7, 0, 9, 0, 255);
      Serial.print("Speed set to level 7 (PWM: ");
      Serial.print(currentSpeed);
      Serial.println(")");
      break;
      
    case '8':
      currentSpeed = map(8, 0, 9, 0, 255);
      Serial.print("Speed set to level 8 (PWM: ");
      Serial.print(currentSpeed);
      Serial.println(")");
      break;
      
    case '9':
      currentSpeed = 255;  // Maximum speed
      Serial.println("Speed set to level 9 (PWM: 255) - MAX");
      break;
      
    default:
      Serial.print("Unknown command: ");
      Serial.println(cmd);
      break;
  }
}

// ========== MOTOR CONTROL FUNCTIONS ==========

// Move Forward: Both motors rotate forward
void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  
  analogWrite(ENA, currentSpeed);  // Left motor speed
  analogWrite(ENB, currentSpeed);  // Right motor speed
}

// Move Backward: Both motors rotate backward
void moveBackward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  
  analogWrite(ENA, currentSpeed);  // Left motor speed
  analogWrite(ENB, currentSpeed);  // Right motor speed
}

// Turn Left: Right motor forward, left motor stopped or backward
void turnLeft() {
  digitalWrite(IN1, LOW);           // Left motor backward
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);          // Right motor forward
  digitalWrite(IN4, LOW);
  
  analogWrite(ENA, currentSpeed);   // Left motor speed
  analogWrite(ENB, currentSpeed);   // Right motor speed
}

// Turn Right: Left motor forward, right motor stopped or backward
void turnRight() {
  digitalWrite(IN1, HIGH);          // Left motor forward
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);           // Right motor backward
  digitalWrite(IN4, HIGH);
  
  analogWrite(ENA, currentSpeed);   // Left motor speed
  analogWrite(ENB, currentSpeed);   // Right motor speed
}

// Stop Motors: All outputs LOW
void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  
  analogWrite(ENA, 0);   // Stop left motor
  analogWrite(ENB, 0);   // Stop right motor
}

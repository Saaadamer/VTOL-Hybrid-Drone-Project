/* * VTOL Tilt-Rotor Flight Controller (Initial Setup)
 * Project: Ruba & SaadEddine Amer
 * Logic: PID Stabilization for ESP32
 */

#include <Wire.h>
#include <Servo.h>

// Define Pins for 4 Brushless Motors (ESCs)
const int motorFrontLeft = 12;
const int motorFrontRight = 13;
const int motorBackLeft = 14;
const int motorBackRight = 15;

// Define Pins for 2 Tilt Servos (Front Motors)
Servo tiltServoLeft;
Servo tiltServoRight;

// PID Constants (To be tuned later)
float Kp = 1.2, Ki = 0.05, Kd = 0.8;
float targetAngle = 0.0; // Level flight
float currentAngle = 0.0;
float error, lastError, pTerm, iTerm, dTerm, pidOutput;

void setup() {
  Serial.begin(115200);
  
  // Attach Tilt Servos
  tiltServoLeft.attach(26);
  tiltServoRight.attach(27);
  
  // Initialize IMU (MPU6050) - Logic to be added
  Serial.println("Initializing VTOL Systems...");
  
  // Set Initial Tilt to 90 degrees (Vertical Take-off mode)
  tiltServoLeft.write(90);
  tiltServoRight.write(90);
}

void loop() {
  // 1. Read IMU Data (Accelerometer/Gyro)
  // currentAngle = readIMU(); 

  // 2. Simple PID Logic for Pitch/Roll
  error = targetAngle - currentAngle;
  pTerm = Kp * error;
  iTerm += Ki * error;
  dTerm = Kd * (error - lastError);
  
  pidOutput = pTerm + iTerm + dTerm;
  lastError = error;

  // 3. Apply PID to Motors (Mixing Logic)
  // motorOutput = throttle + pidOutput;

  delay(10); // 100Hz Refresh Rate
}

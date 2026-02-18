#include <Wire.h>
#include <Servo.h>
#include "i2c_utils.h"

const int IMU_ADDR = 0x68;  
float prevX = 0.0;

Servo brakeServo;   // Servo object

void setup() {
  Serial.begin(9600);
  Wire.begin();
  delay(200);

  // Wake up MPU-6500
  wakeUpDevice(IMU_ADDR, 0x6B, 0x00);
  delay(200);

  Serial.println("INFO: MPU-6500 initialized for braking detection");

  // Attach servo to pin 12
  brakeServo.attach(12);
  brakeServo.write(0);  // start at 0 degrees
}

void loop() {
  // Read raw accelerometer values
  int16_t ax_raw = (int16_t)i2cReadWordFromRegister(IMU_ADDR, 0x3B);
  int16_t ay_raw = (int16_t)i2cReadWordFromRegister(IMU_ADDR, 0x3D);
  int16_t az_raw = (int16_t)i2cReadWordFromRegister(IMU_ADDR, 0x3F);

  // Convert to g
  float ax = ax_raw / 16384.0f;
  float ay = ay_raw / 16384.0f;
  float az = az_raw / 16384.0f;

  Serial.print("Accel(g) -> X: "); Serial.print(ax, 3);
  Serial.print(" Y: "); Serial.print(ay, 3);
  Serial.print(" Z: "); Serial.println(az, 3);

  // Sudden braking threshold
  float brakingThreshold = 0.5; 

  if (prevX != 0.0 && (prevX - ax) > brakingThreshold) {
    Serial.println(">>> SUDDEN BRAKING DETECTED <<<");

    // Move servo to 90 degrees
    brakeServo.write(90);
    delay(500);          // hold for 0.5 seconds
    brakeServo.write(0); // return to 0 degrees
  }

  prevX = ax;
  delay(100); 
}

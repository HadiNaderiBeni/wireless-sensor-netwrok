#include <Wire.h>

#define MPU_ADDR 0x68

unsigned long timestamp;
int16_t accelX, accelY, accelZ;
int16_t gyroX, gyroY, gyroZ;

void setup() {
  Wire.begin();
  Serial.begin(9600);   // Debug
  Serial1.begin(115200); // ESP8266 AT commands
  delay(2000);

  // Wake up MPU6050
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);

  // Test AT command
  Serial1.println("AT");
  delay(1000);
  while(Serial1.available()) Serial.write(Serial1.read());
}

void loop() {
  timestamp = millis();

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B); // ACCEL_XOUT_H
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 14, true);

  accelX = Wire.read()<<8 | Wire.read();
  accelY = Wire.read()<<8 | Wire.read();
  accelZ = Wire.read()<<8 | Wire.read();
  Wire.read(); Wire.read(); // skip temp
  gyroX = Wire.read()<<8 | Wire.read();
  gyroY = Wire.read()<<8 | Wire.read();
  gyroZ = Wire.read()<<8 | Wire.read();

  String data = String(timestamp) + "," +
                String(accelX) + "," + String(accelY) + "," + String(accelZ) + "," +
                String(gyroX) + "," + String(gyroY) + "," + String(gyroZ);

  // Connect to Wi-Fi
  Serial1.println("AT+CWJAP=\"YourSSID\",\"YourPassword\"");
  delay(5000);

  // TCP to MATLAB
  Serial1.print("AT+CIPSTART=\"TCP\",\"");
  Serial1.print("192.168.x.x"); // MATLAB IP
  Serial1.print("\",");
  Serial1.println("5000");
  delay(2000);

  Serial1.print("AT+CIPSEND=");
  Serial1.println(data.length());
  delay(500);
  Serial1.print(data);
  delay(500);

  Serial1.println("AT+CIPCLOSE");

  delay(10); // 100 Hz sample rate
}

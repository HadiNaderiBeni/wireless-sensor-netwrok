#include <DHT.h>

#define DHTPIN 2
#define DHTTYPE DHT11
#define LDRPIN A0

DHT dht(DHTPIN, DHTTYPE);

const char* serverIP = "192.168.x.x"; // MATLAB PC IP
const int serverPort = 5000;

void setup() {
  Serial.begin(9600);  // Serial Monitor
  Serial1.begin(115200); // ESP8266 AT commands
  dht.begin();
  delay(2000);

  // Test AT command
  Serial1.println("AT");
  delay(1000);
  while (Serial1.available()) Serial.println((char)Serial1.read());
}

void loop() {
  unsigned long timestamp = millis();
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();
  int ldrValue = analogRead(LDRPIN);

  String data = String(timestamp) + "," + String(temp) + "," + String(hum) + "," + String(ldrValue);

  // Connect to Wi-Fi (replace SSID/PASSWORD)
  Serial1.println("AT+CWJAP=\"YourSSID\",\"YourPassword\"");
  delay(5000);

  // Start TCP connection
  Serial1.print("AT+CIPSTART=\"TCP\",\"");
  Serial1.print(serverIP);
  Serial1.print("\",");
  Serial1.println(serverPort);
  delay(2000);

  // Send data
  Serial1.print("AT+CIPSEND=");
  Serial1.println(data.length());
  delay(500);
  Serial1.print(data);
  delay(500);

  // Close connection
  Serial1.println("AT+CIPCLOSE");

  delay(1000); // 1 Hz
}

#include <DHT.h>
const int DHT_PIN = 4;
DHT dht(DHT_PIN, DHT22);
const int LED_PIN = 18;
int readingCount = 0;
void setup() {
  Serial.begin(115200);
  Serial.println("ESP32 System Started");
  pinMode(18, OUTPUT);
  dht.begin();
}

void loop() {
  digitalWrite(LED_PIN, HIGH);
  delay(1000);

  digitalWrite(LED_PIN, LOW);
  delay(1000);

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("Failed to read DHT22");
    return;
  }

  readingCount++;

  Serial.print("Reading ");
  Serial.print(readingCount);
  Serial.print(" | Temperature: ");
  Serial.print(temperature);
  Serial.print(" C | Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");
}
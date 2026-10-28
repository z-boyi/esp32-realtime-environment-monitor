#include <DHT.h>
const int DHT_PIN = 4;
DHT dht(DHT_PIN, DHT22);
const int LED_PIN = 18;
const float TEMP_THRESHOLD = 30.0;
int readingCount = 0;
void setup() {
  Serial.begin(115200);
  Serial.println("ESP32 System Started");
  pinMode(18, OUTPUT);
  dht.begin();
}

void loop() {
  delay(2000);
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("Failed to read DHT22");
    return;
  }

  if (temperature >= TEMP_THRESHOLD) {
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(LED_PIN, LOW);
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
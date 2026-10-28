#include <DHT.h>

// Hardware configuration
const int DHT_PIN = 4;
const int LED_PIN = 18;

DHT dht(DHT_PIN, DHT22);

// Alarm threshold in degrees Celsius
const float TEMP_THRESHOLD = 30.0;

// Sampling interval in milliseconds
const unsigned long SAMPLE_INTERVAL = 2000;
unsigned long lastSampleTime = 0;

// Number of successful sensor readings
int readingCount = 0;

void setup() {
  // Initialize serial communication and hardware
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  dht.begin();

  Serial.println("ESP32 System Started");
}

void loop() {
  unsigned long currentTime = millis();

  // Skip this iteration until the sampling interval has elapsed.
  // Unlike delay(), this allows loop() to keep running.
  if (currentTime - lastSampleTime < SAMPLE_INTERVAL) {
    return;
  }

  lastSampleTime = currentTime;

  // Read temperature in Celsius and relative humidity in percent
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  // Skip invalid readings; the LED retains its previous state
  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("Failed to read DHT22");
    return;
  }

  // Turn on the LED when the temperature reaches the threshold
  if (temperature >= TEMP_THRESHOLD) {
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(LED_PIN, LOW);
  }

  readingCount++;

  // Print the reading number, temperature, and humidity
  Serial.print("Reading ");
  Serial.print(readingCount);
  Serial.print(" | Temperature: ");
  Serial.print(temperature);
  Serial.print(" C | Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");
}

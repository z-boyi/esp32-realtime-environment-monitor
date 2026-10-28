#include <DHT.h>

// Hardware configuration
const int DHT_PIN = 4;
const int LED_PIN = 18;

DHT dht(DHT_PIN, DHT22);

// Separate thresholds prevent rapid alarm switching
const float TEMP_ALARM_ON = 30.0;
const float TEMP_ALARM_OFF = 28.0;

// Remember whether the temperature alarm is active
bool alarmActive = false;

// Sampling interval in milliseconds
const unsigned long SAMPLE_INTERVAL = 2000;
unsigned long lastSampleTime = 0;

// Number of successful sensor readings
int readingCount = 0;

// Operating states of the monitoring system
enum SystemState {
  NORMAL,
  TEMP_ALARM,
  SENSOR_ERROR
};

// Convert a system state into readable serial output
const char* stateToString(SystemState state) {
  switch (state) {
    case NORMAL:
      return "NORMAL";
    case TEMP_ALARM:
      return "TEMP_ALARM";
    case SENSOR_ERROR:
      return "SENSOR_ERROR";
    default:
      return "UNKNOWN";
  }
}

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

  SystemState state;

  if (isnan(temperature) || isnan(humidity)) {
    state = SENSOR_ERROR;

    // Keep the LED on to indicate that attention is required.
    // Preserve alarmActive until a valid temperature is available.
    digitalWrite(LED_PIN, HIGH);

    Serial.print("State: ");
    Serial.print(stateToString(state));
    Serial.println(" | Failed to read DHT22");
    return;
  }

  // Activate at 30 C; clear at 28 C; retain state in between
  if (!alarmActive && temperature >= TEMP_ALARM_ON) {
    alarmActive = true;
  } else if (alarmActive && temperature <= TEMP_ALARM_OFF) {
    alarmActive = false;
  }

  state = alarmActive ? TEMP_ALARM : NORMAL;

  digitalWrite(LED_PIN, state == NORMAL ? LOW : HIGH);

  readingCount++;

  // Print the reading number, temperature, and humidity
  Serial.print("Reading ");
  Serial.print(readingCount);
  Serial.print(" | Temperature: ");
  Serial.print(temperature);
  Serial.print(" C | Humidity: ");
  Serial.print(humidity);
  Serial.print(" % | Alarm: ");
  Serial.print(alarmActive ? "ON" : "OFF");
  Serial.print(" | State: ");
  Serial.println(stateToString(state));
}

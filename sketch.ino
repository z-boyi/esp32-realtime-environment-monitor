#include <DHT.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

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

// OLED configuration: 128 x 64 pixels, no dedicated reset pin
Adafruit_SSD1306 display(128, 64, &Wire, -1);
bool displayReady = false;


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

// Draw the latest readings and system state
void updateDisplay(float temperature, float humidity,
                   SystemState state) {
  if (!displayReady) {
    return;
  }

  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("ESP32 Monitor");
  display.println();

  if (state == SENSOR_ERROR) {
    // Do not show invalid readings
    display.println("Sensor read failed");
    display.println("Check DHT22 wiring");
  } else {
    display.print("Temp: ");
    display.print(temperature, 1);
    display.println(" C");

    display.print("Humidity: ");
    display.print(humidity, 1);
    display.println(" %");
  }

  display.println();
  display.print("State: ");
  display.println(stateToString(state));

  // Transfer the drawing buffer to the physical display
  display.display();
}

// Update the alarm using hysteresis and return the system state
SystemState updateAlarm(float temperature, bool sensorValid) {
  if (!sensorValid) {
    digitalWrite(LED_PIN, HIGH);
    return SENSOR_ERROR;
  }

  // Retain the previous alarm state between the two thresholds
  if (!alarmActive && temperature >= TEMP_ALARM_ON) {
    alarmActive = true;
  } else if (alarmActive && temperature <= TEMP_ALARM_OFF) {
    alarmActive = false;
  }

  digitalWrite(LED_PIN, alarmActive ? HIGH : LOW);

  return alarmActive ? TEMP_ALARM : NORMAL;
}

// Test-only fault injection, controlled through the serial monitor
bool simulateSensorError = false;

// 'e' enables a simulated sensor error; 'r' restores normal readings
void handleSerialCommands() {
  while (Serial.available() > 0) {
    char command = Serial.read();

    if (command == 'e') {
      simulateSensorError = true;
      Serial.println("Test: sensor error enabled");
    } else if (command == 'r') {
      simulateSensorError = false;
      Serial.println("Test: normal readings restored");
    }
  }
}

void setup() {
  // Initialize serial communication and hardware
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  dht.begin();

  Serial.println("ESP32 System Started");

  // Initialize I2C: SDA = GPIO 21, SCL = GPIO 22
  Wire.begin(21, 22);

  displayReady = display.begin(SSD1306_SWITCHCAPVCC, 0x3C);

  if (!displayReady) {
    Serial.println("OLED initialization failed");
  } else {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.println("ESP32 Monitor");
    display.println("Waiting for data...");
    display.display();
  }
}

void loop() {
  handleSerialCommands();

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

  // Validate readings and update the alarm
  bool sensorValid = !simulateSensorError && !isnan(temperature) && !isnan(humidity);
  SystemState state = updateAlarm(temperature, sensorValid);

  if (!sensorValid) {
    Serial.print("State: ");
    Serial.print(stateToString(state));
    Serial.println(" | Failed to read DHT22");

    updateDisplay(temperature, humidity, state);
    return;
  }

  readingCount++;

  // Record when this sampling cycle started
  Serial.print("Time: ");
  Serial.print(currentTime);
  Serial.print(" ms | ");
  // Print the reading number, temperature, and humidity
  Serial.print("Reading ");
  Serial.print(readingCount);
  Serial.print(" | Temperature: ");
  Serial.print(temperature);
  Serial.print(" C | Humidity: ");
  Serial.print(humidity);
  Serial.print(" % | Alarm: ");
  Serial.print(alarmActive ? "ON" : "OFF");

  Serial.print("Time: ");
  Serial.print(currentTime);
  Serial.print(" ms | ");

  Serial.print(" | State: ");
  Serial.println(stateToString(state));

  updateDisplay(temperature, humidity, state);
}

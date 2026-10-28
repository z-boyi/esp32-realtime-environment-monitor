const int LED_PIN = 18;
int readingCount = 0;
void setup() {
  Serial.begin(115200);
  Serial.println("ESP32 System Started");
  pinMode(18, OUTPUT);
}

void loop() {
  digitalWrite(LED_PIN, HIGH);
  delay(1000);

  digitalWrite(LED_PIN, LOW);
  delay(1000);

  readingCount++;
  Serial.print("Sensor reading count: ");
  Serial.println(readingCount);
}

# ESP32 Real-Time Environment Monitor

An ESP32 temperature and humidity monitor written in C++ (Arduino framework) and simulated in [Wokwi](https://wokwi.com/projects/479164032548975617). It reads a DHT22 sensor every 2 seconds, drives an LED alarm with hysteresis, shows live readings on an SSD1306 OLED, and detects and recovers from sensor failures.

The project was built in small steps, one feature per commit, starting from a blinking LED.

**[▶ Run the simulation in Wokwi](https://wokwi.com/projects/479164032548975617)**

---

## Features

- **Temperature and humidity sampling** from a DHT22 every 2000 ms
- **Non-blocking timing** with `millis()` instead of `delay()`, so `loop()` keeps handling serial input between samples
- **LED alarm with hysteresis:** turns on at **30 °C**, turns off only at **28 °C** or below
- **Explicit system states:** `NORMAL`, `TEMP_ALARM`, `SENSOR_ERROR`
- **Sensor error handling:** invalid (`NaN`) readings switch to `SENSOR_ERROR`, light the LED and hide numbers on the display
- **OLED display** (128 × 64, I2C) showing temperature, humidity and current state
- **Serial log** with timestamp, reading number, values, alarm and state
- **Fault injection for testing:** type `e` in the serial monitor to simulate a sensor failure, `r` to restore

---

## Hardware

| Part | Connection |
|---|---|
| ESP32 DevKit C v4 | — |
| DHT22 sensor | DATA → GPIO 4, VCC → 3V3, GND → GND |
| Red LED + 240 Ω resistor | GPIO 18 → resistor → LED anode, LED cathode → GND |
| SSD1306 OLED (I2C, address `0x3C`) | SDA → GPIO 21, SCL → GPIO 22, VCC → 3V3, GND → GND |

The full wiring is in [`diagram.json`](diagram.json) and opens directly in Wokwi.

---

## How it works

```
loop()
 ├─ handleSerialCommands()        'e' / 'r' fault injection
 ├─ 2000 ms elapsed? ── no ──▶ return
 ├─ read temperature + humidity
 ├─ sensorValid = no injected fault && neither value is NaN
 ├─ updateAlarm()  ──▶ SystemState
 ├─ print to serial
 └─ updateDisplay()
```

### State machine

| Current | Condition | Next | LED |
|---|---|---|---|
| any | reading invalid | `SENSOR_ERROR` | ON |
| `NORMAL` | temperature ≥ 30 °C | `TEMP_ALARM` | ON |
| `TEMP_ALARM` | temperature ≤ 28 °C | `NORMAL` | OFF |
| `TEMP_ALARM` | 28 °C < temperature < 30 °C | stays `TEMP_ALARM` | ON |
| `SENSOR_ERROR` | reading valid again | `NORMAL` or `TEMP_ALARM`, based on the alarm state before the error | depends |

### Design decisions

- **Why hysteresis?** With a single 30 °C threshold, a temperature hovering around 30 °C would switch the alarm on and off every sample. Using a 2 °C gap means the alarm changes state only on a real trend.
- **Why `millis()` instead of `delay()`?** `delay(2000)` blocks the whole board. With a timestamp comparison, the loop keeps running, so serial commands are handled right away and more tasks can be added without changing the timing. The check `currentTime - lastSampleTime < SAMPLE_INTERVAL` uses unsigned subtraction, so it still works when `millis()` wraps around after about 49 days.
- **Why keep the alarm state through a sensor error?** A sensor glitch should not clear a real high-temperature alarm. After recovery, the previous alarm state is kept until the temperature falls to 28 °C.
- **Why a fault-injection command?** Unplugging a wire in the simulator requires a restart. The `e` / `r` commands test recovery while the board keeps running.
- **Display failure is non-fatal.** If the OLED does not initialise, the system logs a message and continues with serial output and the LED.

---

## Testing

All tests were run in the Wokwi simulation by changing the DHT22's temperature and humidity. Full tables with procedures and results are in [`docs/test-results.md`](docs/test-results.md).

| Group | Tests | Result |
|---|---|---|
| Functional (alarm, hysteresis, humidity, wire disconnected) | 8 | All pass |
| OLED integration | 6 | All pass |
| Fault injection and recovery without restart | 4 | All pass |

The fault-injection tests cover the software path only and do not replace testing a physically disconnected sensor.

---

## Running it

**In the browser (easiest):** open the [Wokwi project](https://wokwi.com/projects/479164032548975617) and press ▶. Click the DHT22 to change temperature and humidity, and type `e` or `r` in the serial monitor.

**Locally in Wokwi:** create a new ESP32 project, then copy in `sketch.ino`, `diagram.json` and `libraries.txt`.

**On real hardware (Arduino IDE):**
1. Install ESP32 board support.
2. Install the libraries *DHT sensor library*, *Adafruit SSD1306* and *Adafruit GFX Library*.
3. Wire the parts as in the table above, select **ESP32 Dev Module**, and upload `sketch.ino`.
4. Open the serial monitor at **115200 baud**.

Example serial output:

```
ESP32 System Started
Time: 2001 ms | Reading 1 | Temperature: 25.50 C | Humidity: 32.50 % | Alarm: OFF | State: NORMAL
```

---

## Project history

| Step | Commit |
|---|---|
| 1 | LED blink and serial output |
| 2 | DHT22 temperature and humidity readings |
| 3 | LED alarm on a temperature threshold |
| 4 | `millis()` scheduling instead of `delay()` |
| 5 | Hysteresis on the alarm |
| 6 | Explicit system states and sensor error indication |
| 7 | Documented functional tests |
| 8 | OLED display, then OLED integration tests |
| 9 | Alarm logic moved into `updateAlarm()` |
| 10 | Timestamps in readings and error logs |
| 11 | Serial fault injection to test recovery |

---

## Next steps

- Connect to Wi-Fi and publish readings over MQTT or HTTP
- Store thresholds in non-volatile memory and change them over serial
- Debounce sensor errors (for example, require 3 failed reads before `SENSOR_ERROR`)
- Add a buzzer or a separate LED for sensor errors versus temperature alarms
- Test on physical hardware

## Libraries

- [DHT sensor library](https://github.com/adafruit/DHT-sensor-library) (Adafruit)
- [Adafruit SSD1306](https://github.com/adafruit/Adafruit_SSD1306)
- [Adafruit GFX Library](https://github.com/adafruit/Adafruit-GFX-Library)

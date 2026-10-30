## Functional Tests

Tests are performed using the Wokwi ESP32 simulation.
Sampling interval: 2000 ms.
Alarm activation threshold: 30 C.
Alarm clearing threshold: 28 C.

| Test | Procedure | Expected result | Actual result | Status |
|---|---|---|---|---|
| Normal operation | Start at 25 C | LED OFF; state NORMAL | LED OFF; state NORMAL | PASS |
| Alarm activation | Increase temperature to 30 C | LED ON; state TEMP_ALARM | LED ON; state TEMP_ALARM | PASS |
| Hysteresis hold | After activation, decrease to 29 C | LED stays ON; state TEMP_ALARM | LED stays ON; state TEMP_ALARM | PASS |
| Alarm clearing | Decrease temperature to 28 C | LED OFF; state NORMAL | LED OFF; state NORMAL | PASS |
| Below activation threshold | After clearing, increase to 29 C | LED stays OFF; state NORMAL | LED stays OFF; state NORMAL | PASS |
| Humidity reading | Change humidity from 40% to 70% | Serial output updates to approximately 70% | Serial output shows 70.00% | PASS |
| Sensor failure | Stop simulation, disconnect DHT22 data wire, restart | LED ON; state SENSOR_ERROR | LED ON; State: SENSOR_ERROR; Failed to read DHT22 | PASS |
| Sensor restored after restart | Stop simulation, reconnect data wire, restart at 25 C | Valid readings; LED OFF; state NORMAL | Valid readings; LED OFF; state NORMAL | PASS |

## OLED Integration Tests

| Test | Expected result | Actual result | Status |
|---|---|---|---|
| Normal display | Valid readings and NORMAL | Valid readings and NORMAL | PASS |
| Alarm display | TEMP_ALARM at 30 C; retained at 29 C | TEMP_ALARM at 30 C; retained at 29 C | PASS |
| Alarm clearing | NORMAL at 28 C | NORMAL at 28 C| PASS |
| Humidity update | Display updates to 70.0% | Display updates to 70.0% | PASS |
| Sensor error display | Error message and SENSOR_ERROR; no numeric readings | Error message and SENSOR_ERROR; no numeric readings | PASS |
| Sensor restored after restart | Valid readings displayed again | Valid readings displayed again | PASS |

## Sensor Fault Injection and Recovery Tests

During simulation, enter `e` in the serial monitor to simulate
invalid sensor readings. Enter `r` to restore normal readings.
State changes take effect at the next sampling cycle.

| Test | Procedure | Expected result | Actual result | Status |
|---|---|---|---|---|
| Simulated sensor failure | Start at 25 C, enter `e` | SENSOR_ERROR; LED ON; OLED shows error without numeric readings | SENSOR_ERROR; LED ON; OLED shows error without numeric readings | PASS |
| Recovery without restart | After simulated failure, keep temperature at 25 C and enter `r` | NORMAL; LED OFF; OLED displays valid readings again | NORMAL; LED OFF; OLED displays valid readings again | PASS |
| Alarm retained after recovery | Trigger alarm at 30 C, enter `e`, change temperature to 29 C, then enter `r` | TEMP_ALARM; LED ON; previous alarm state retained |  TEMP_ALARM; LED ON; previous alarm state retained | PASS |
| Alarm clears after recovery | After the previous test, decrease temperature to 28 C | NORMAL; LED OFF | NORMAL; LED OFF | PASS |

### Scope

These tests verify software handling of invalid readings and recovery
without restarting the ESP32. They do not replace physical sensor
disconnection tests.
# Functional Tests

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
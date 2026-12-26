# MB-CAR — MB Robot Car

A DIY two-wheel Arduino robot car built by Tech-Stuido with ChatGPT assistance. The builder assembled the hardware, uploaded sketches and tested the physical robot; ChatGPT assisted with wiring, code and debugging.

## Current milestone
Both motors now drive forward correctly. The right motor is mounted in the opposite orientation, so its direction signals are inverted in software. Arduino upload, ultrasonic readings, individual motor operation and corrected forward motion were confirmed by the builder. Autonomous navigation is still experimental.

## Hardware
- Arduino Uno-compatible 5V board (CH340 USB serial)
- TB6612FNG motor driver, board marked 177
- Two 3–6V TT geared DC motors
- HC-SR04 ultrasonic sensor
- Two mini breadboards, jumper wires, chassis and wheels
- 5V 3A USB power bank and USB-C breakout

## Start here
Read [wiring and power](docs/WIRING.md) before connecting power. Open one sketch at a time in Arduino IDE, select Arduino Uno and the detected serial port. Upload with motor power disconnected. Serial Monitor: 115200 baud.

| Sketch | Purpose | Status |
|---|---|---|
| [Board test](sketches/board_test/board_test.ino) | Blink and serial output | Confirmed |
| [Distance test](sketches/distance_test/distance_test.ino) | HC-SR04 readings | Confirmed |
| [Motor test](sketches/motor_test/motor_test.ino) | Individual motors | Confirmed concept; corrected direction applied |
| [Forward test](sketches/forward_test/forward_test.ino) | Continuous forward, wheels lifted only | Direction confirmed |
| [Obstacle stop](sketches/obstacle_stop/obstacle_stop.ino) | Forward with sensor stop | Revised, not validated |
| [Obstacle scan](sketches/obstacle_scan/obstacle_scan.ino) | Compare left/right clearance | Experimental, not validated |

See [build history and video notes](docs/BUILD_HISTORY.md).

## Safety
Adult supervision for electrical work. Disconnect both power sources when wiring. Verify voltage, polarity and motor stall current against driver, supply, connector and wire ratings. Keep wheels lifted for initial testing. Provide an accessible physical motor power cutoff; software is not a safety guarantee. Never connect motor wires directly to Arduino outputs. A single forward-facing sensor cannot see side or rear obstacles. Do not run continuous-forward code on the floor.

The final design uses Arduino, not ESP32, voice recognition or a camera. No external libraries are required.

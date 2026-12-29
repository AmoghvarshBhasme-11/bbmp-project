# Automated Stray Animal Feeder (BBMP Project)

An ESP32-based automated dry-food dispenser concept for public spaces, intended to make food available to stray dogs and cats while reducing unnecessary dispensing.

The current firmware uses a PIR motion sensor and an ultrasonic distance sensor together to confirm that an animal/object is nearby before operating a servo-driven dispensing gate.

## Repository contents

```text
bbmp-project/
├── firmware/
│   └── esp32_feeder/
│       └── esp32_feeder.ino
├── docs/
│   ├── hardware-and-wiring.md
│   └── firmware-behaviour.md
├── .gitignore
└── README.md
```

## Current firmware features

- ESP32 control using Arduino framework.
- PIR motion detection with a 15-second trigger-memory window.
- HC-SR04-style ultrasonic distance check with a 40 cm threshold.
- Requires the ultrasonic detection condition to remain true for 10 seconds before dispensing.
- Operates a continuous-rotation servo to open and close the gate.
- Keeps the gate open for 5 seconds during dispensing.
- Applies a 10-second cooldown after a dispensing cycle (currently configured for testing).
- Prints sensor readings and state messages to the Serial Monitor.

## Hardware used by this firmware

| Component | ESP32 connection | Notes |
|---|---:|---|
| Ultrasonic TRIG | GPIO 5 | Trigger output |
| Ultrasonic ECHO | GPIO 18 | Echo input; use appropriate 3.3 V level protection if the sensor's ECHO output is 5 V |
| Servo signal | GPIO 13 | Continuous-rotation servo control |
| PIR output | GPIO 27 | Digital motion signal |
| Sensor/servo ground | GND | Grounds must be common |

The project hardware discussed also includes a food-storage/dispenser assembly and a solar/battery power arrangement. Those integrations are not implemented in this firmware file unless their code and wiring are added separately.

## Software requirements

- Arduino IDE or another Arduino-compatible build environment.
- ESP32 board support package.
- `ESP32Servo` library.

## Uploading the firmware

1. Install the ESP32 board package in Arduino IDE.
2. Install the **ESP32Servo** library using Library Manager.
3. Open `firmware/esp32_feeder/esp32_feeder.ino`.
4. Select the correct ESP32 board and serial port.
5. Connect the sensors and servo according to [hardware and wiring](docs/hardware-and-wiring.md).
6. Upload the sketch.
7. Open Serial Monitor at **115200 baud**.
8. Allow the PIR sensor to stabilise for approximately 30–60 seconds after power-up.

## Important calibration notes

- `DETECTION_DISTANCE_CM` sets the ultrasonic detection threshold.
- `REQUIRED_STAY_TIME` sets the continuous confirmation duration.
- `DOOR_OPEN_TIME` sets how long the gate remains open.
- `COOLDOWN_TIME` is currently 10 seconds for testing. Increase it before deployment if the feeding policy requires a longer interval.
- `SERVO_CLOCKWISE`, `SERVO_ANTICLOCKWISE`, `SERVO_STOP`, and `DOOR_ROTATE_TIME` must be calibrated for the actual servo and mechanical gate.

A continuous-rotation servo is controlled by speed/direction and time, not by an absolute angle. The 500 ms movement duration is therefore a calibration value, not a guaranteed 60-degree movement.

## Safety and deployment notes

- Do not power an MG996R-class servo directly from the ESP32 5 V pin. Use a suitably rated external supply and connect its ground to ESP32 ground.
- Check the ultrasonic ECHO voltage before connecting it to the ESP32. ESP32 GPIOs are not 5 V tolerant; use a divider or level shifter if required.
- Test the gate without food first and verify that it cannot trap or injure an animal.
- Protect electronics from rain, dust, chewing, and tampering; provide strain relief and a safe enclosure.
- This is a prototype firmware baseline, not a certified unattended public-space appliance. Supervised testing and mechanical fail-safe checks are required before deployment.

## Planned / separate integrations

The broader project concept has included load-cell-based food-level measurement, remote/mobile monitoring, and solar/battery power. These are not represented as completed firmware features in this repository. Add their source code, wiring, calibration procedure, and test evidence when those modules are ready.

## License

No license has been selected. Until a license is added, the default copyright rules apply; others do not automatically receive permission to reuse or distribute this code.

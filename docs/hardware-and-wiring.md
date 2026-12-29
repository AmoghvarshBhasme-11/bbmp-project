# Hardware and Wiring Notes

## Firmware pin mapping

| Device signal | ESP32 GPIO |
|---|---:|
| Ultrasonic TRIG | 5 |
| Ultrasonic ECHO | 18 |
| Servo signal | 13 |
| PIR digital output | 27 |

Connect the grounds of the ESP32, sensors, and external servo supply together.

## Power considerations

- Use a separate regulated supply capable of handling the servo's peak current. The MG996R can draw substantially more current than an ESP32 board can provide.
- Connect the external servo supply ground to ESP32 GND so the PWM signal has a common reference.
- Verify the ultrasonic module's ECHO voltage. If it is 5 V, add a suitable voltage divider or logic-level shifter before GPIO 18.
- Size the battery, charge controller, solar panel, and buck converter for the actual loads and charging requirements. Do not connect a panel or battery directly to ESP32 GPIO pins.

## Mechanical notes

The firmware assumes a continuous-rotation servo driving a gate mechanism. Tune the direction values and movement duration with the mechanism unloaded first. Ensure the gate has physical stops and cannot jam or pinch an animal.

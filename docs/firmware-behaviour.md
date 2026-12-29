# Firmware Behaviour

1. Read the ultrasonic distance and PIR digital output.
2. When PIR is HIGH, record the latest trigger time. Keep the PIR event valid for up to 15 seconds after the latest HIGH reading.
3. Treat an ultrasonic reading as detected when it is greater than zero and no more than 40 cm.
4. When both the PIR memory and ultrasonic detection are active, start a confirmation timer.
5. If the ultrasonic detection condition remains true until 10 seconds have elapsed, run the gate cycle:
   - command clockwise rotation for 500 ms;
   - stop the servo;
   - keep the gate open for 5 seconds;
   - command anticlockwise rotation for 500 ms;
   - stop the servo.
6. Start a 10-second cooldown. During cooldown, the gate will not open.
7. After cooldown, reset the dispensing state and allow a new detection cycle.

## Current implementation detail

The confirmation timer is reset whenever the combined PIR-memory and ultrasonic condition becomes false. The PIR memory itself is refreshed whenever the PIR output is HIGH. Timing is implemented with `millis()` for detection/cooldown and blocking `delay()` calls during the gate cycle.

## Test checklist

- [ ] PIR output is stable after warm-up.
- [ ] Ultrasonic readings are plausible at known distances.
- [ ] An object outside 40 cm does not start confirmation.
- [ ] An object inside 40 cm without a recent PIR event does not dispense.
- [ ] Leaving the detection range resets the 10-second confirmation timer.
- [ ] The gate opens, remains open, and closes without binding.
- [ ] Cooldown prevents a second cycle until it expires.
- [ ] Power loss or sensor failure leaves the mechanism in a safe physical state.

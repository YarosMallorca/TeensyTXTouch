# Teensy TX Touch

Teensy TX Touch is a firmware that allows you to control RC transmitters via the Trainer port using PPM, by reading input from capacitive touch sensors connected to a Teensy microcontroller.

> [!CAUTION]
> This project involves working with RC transmitters and aircraft. Improper use can lead to loss of control of the aircraft, which may result in damage or injury. Always test in a safe environment and ensure you have a way to regain control of your aircraft. **I am not responsible for any damage or injury caused by the use of this project. Use at your own risk and liability!**

## Hardware Requirements

- A Teensy board _(this is specifically designed for Teensy, I might add support for Arduinos in the future)_
- A mono or stereo 3.5mm TRS cable to connect the Teensy to the Trainer port of your RC transmitter.
- Wires that can serve as touch sensors
- A USB cable to connect the Teensy to your computer.

## Wiring Diagram

Cut off one side of the 3.5mm TRS cable and strip the wires, then connect them to the Teensy as follows:

| TRS Pin | Teensy Pin | Function          |
| ------- | ---------- | ----------------- |
| Sleeve  | GND        | Ground            |
| Tip     | PPM_PIN    | PPM Signal Output |

Valid PPM pins by board type:

```txt
Teensy 3.6, 3.5:  5, 6, 9, 10, 20, 21, 22, 23
Teensy 3.2, 3.1:  5, 6, 9, 10, 20, 21, 22, 23
Teensy LC:        6, 9, 10, 20, 22, 23
Teensy 4.0:       6, 9, 10, 11, 12, 13, 14, 15, 18, 19
```

Wire cables to the analog inputs of the Teensy for the capacitive touch sensors.
Check the Pinout for your specific Teensy model for available Touch pins.

## Software Setup

- Install the [Arduino IDE](https://www.arduino.cc/en/software/) (version 2.0 or later)
- Install the [Teensyduino add-on](https://www.pjrc.com/teensy/td_download.html) for Arduino IDE
- Open the `RC.ino` file in the Arduino IDE
- Select the board in Tools > Board > Teensy
- Select the correct USB type in Tools > USB Type > Serial
- Set Optimize in Tools > Optimize > Fastest
- Adjust any of the following parameters in `RC.ino` as needed:

  - `PPM_PIN`: The pin used for PPM output (default 23)
  - `MAX_CHANNELS`: The number of channels to output (default 16, max 16)
  - `PINS`: Define the analog pins used for capacitive touch inputs
  - `TOUCH_DEADZONE`: The value that is being read without touching the sensor
  - `TOUCH_MAX`: The maximum value when the sensor is fully touched
  - `SMOOTHING`: How much to smooth the touch input values

- Upload the code to the Teensy board

## Usage

- Connect the Teensy to your computer via USB
- Connect the Teensy to the Trainer port of your RC transmitter using the 3.5mm TRS cable
- On your radio, turn on the Trainer mode (in EdgeTX, this is under Model Setup > Trainer > Mode: "Master/Jack"; then adding a Special Function "Trainer" to activate the Trainer output, set it to a switch, add one for each channel you want to control) this way you can enable/disable the Trainer output as needed
- Touch the capacitive touch sensors to control the channels

## Acknowledgements

- [PulsePosition Library](https://github.com/PaulStoffregen/PulsePosition) by Paul Stoffregen for generating PPM signals

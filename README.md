# 🔐 Arduino Keypad Door Lock

A PIN-controlled door lock built on an **Arduino Uno**, simulated in [Wokwi](https://wokwi.com). Enter a code on a 4x4 keypad, and a servo unlocks the door. Wrong codes trigger a buzzer, and three failed attempts lock the system out for 30 seconds.

> Author: **Mounika**

▶️ **[Try it live in Wokwi](https://wokwi.com/projects/482952535566287873)**

## Features

- 4x4 membrane keypad for PIN entry (`#` to submit, `*` to clear or re-lock)
- 16x2 I2C LCD showing status, entered digits and lockout countdown
- Servo-driven lock (0° locked, 90° unlocked)
- Red LED = locked, green LED = unlocked, red LED blinks during lockout
- Buzzer feedback for key presses, success, and wrong codes
- Auto re-lock after 5 seconds
- Entry timeout after 10 seconds of inactivity
- 3 wrong attempts triggers a 30 second lockout
- Non-blocking design using `millis()` and a simple state machine

## Hardware

| Component | Qty |
|---|---|
| Arduino Uno | 1 |
| 4x4 membrane keypad | 1 |
| 16x2 LCD with I2C backpack (address `0x27`) | 1 |
| SG90-style servo | 1 |
| Red LED | 1 |
| Green LED | 1 |
| 220 Ω resistor | 2 |
| Piezo buzzer | 1 |

## Wiring

| Part | Pin | Arduino |
|---|---|---|
| Keypad rows R1-R4 | | D9, D8, D7, D6 |
| Keypad columns C1-C4 | | D5, D4, D3, D2 |
| LCD | SDA / SCL | A4 / A5 |
| LCD | VCC / GND | 5V / GND |
| Servo | PWM | D10 |
| Servo | V+ / GND | 5V / GND |
| Red LED | anode (via 220 Ω) | D11 |
| Green LED | anode (via 220 Ω) | D12 |
| Buzzer | + | D13 |
| LEDs and buzzer | cathode / − | GND |

The full circuit is in [`diagram.json`](diagram.json).

## Libraries

- [Keypad](https://github.com/Chris--A/Keypad)
- [LiquidCrystal_I2C](https://github.com/johnrickman/LiquidCrystal_I2C)
- Servo (built in to the Arduino IDE)
- Wire (built in to the Arduino IDE)

For Wokwi, add these to `libraries.txt`:

```
Keypad
LiquidCrystal I2C
Servo
```

## Getting started

### Run in Wokwi

Open the [live project](https://wokwi.com/projects/482952535566287873) and press **Start Simulation**.

To run your own copy instead:

1. Create a new Arduino Uno project at [wokwi.com](https://wokwi.com).
2. Replace the contents of `sketch.ino` and `diagram.json` with the files from this repo.
3. Add the libraries listed above to `libraries.txt`.
4. Press **Start Simulation**.

### Run on real hardware

1. Wire the circuit as shown above.
2. Install the libraries through the Arduino IDE Library Manager.
3. Open `sketch.ino` and upload it to your Uno.

## Usage

| Action | Result |
|---|---|
| Type the code, then press `#` | Checks the PIN |
| Press `*` | Clears the entry, or re-locks when unlocked |
| Correct PIN (default `1234`) | Servo unlocks, green LED on, re-locks after 5 s |
| Wrong PIN | Buzzer sounds, attempt count goes up |
| 3 wrong PINs | 30 s lockout with countdown on the LCD |

## Configuration

Edit the constants at the top of the sketch:

```cpp
const char PASSCODE[] = "1234";
const byte MAX_ATTEMPTS = 3;
const unsigned long RELOCK_MS = 5000;
const unsigned long LOCKOUT_MS = 30000;
const unsigned long ENTRY_TIMEOUT_MS = 10000;
const int SERVO_LOCKED = 0;
const int SERVO_UNLOCKED = 90;
const bool SHOW_DIGITS = true;   // false = show * instead of numbers
```

## How it works

```
LOCKED ──key──▶ ENTERING ──correct PIN──▶ UNLOCKED ──5 s / *──▶ LOCKED
                   │                                              ▲
                   └─ wrong PIN x3 ──▶ LOCKOUT ──30 s─────────────┘
```

## Notes and limitations

- The PIN is hard-coded and stored in flash. This is a learning project, not a security product.
- The lockout resets if the board loses power.
- With a real servo, use a separate 5V supply (shared GND) to avoid resets and LCD glitches from current spikes.
- Set `SHOW_DIGITS` to `false` so the PIN isn't displayed on the LCD.

## Ideas for improvement

- Store the PIN and attempt counter in EEPROM
- Add a "change PIN" mode
- Log access attempts to the Serial Monitor or an SD card
- Add an RFID or fingerprint second factor

## License

Released under the [MIT License](LICENSE).

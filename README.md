🔐 Lock State Machine Using Arduino

Project Description

The Lock State Machine is an Arduino-based security system that uses password authentication to control door access. It uses a keypad to enter the password, an LCD to display status, and a servo motor to lock and unlock the door.

Components Used

- Arduino Uno
- 4×4 Keypad
- 16×2 I2C LCD
- Servo Motor
- Red and Green LEDs
- Buzzer
- 220Ω Resistors

Technologies Used

- Arduino Programming (C++)
- Embedded Systems
- Wokwi Simulator
- Finite State Machine (FSM)

Working Principle

1. The system starts in the LOCKED state.
2. The user enters a password using the keypad.
3. Press "#" to verify the password.
4. If correct, the servo unlocks the door and the green LED turns ON.
5. If incorrect, the system remains locked and the buzzer gives an alert.
6. After three incorrect attempts, the system enters LOCKOUT mode for 30 seconds.
7. The door automatically locks after five seconds.

FSM States

- LOCKED: Door remains locked.
- ENTERING: Accepts password input.
- UNLOCKED: Grants access with the correct password.
- LOCKOUT: Temporarily blocks access after three incorrect attempts.

Default Password

"1234"

Features

- Password-based authentication.
- Automatic locking and unlocking.
- Three-attempt security limit.
- LCD status display.
- LED and buzzer indications.
- Automatic relocking.

Applications

- Smart door locks.
- Home security systems.
- Electronic lockers.
- Access control systems.

Conclusion

This project demonstrates the use of a Finite State Machine in an Arduino-based security system, combining password verification and automatic door control.

Author

Mounika

#include <Keypad.h>
#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ---------- Settings ----------
const char PASSCODE[] = "1234";
const byte MAX_ATTEMPTS = 3;
const unsigned long RELOCK_MS = 5000;
const unsigned long LOCKOUT_MS = 30000;
const unsigned long ENTRY_TIMEOUT_MS = 10000;
const int SERVO_LOCKED = 0;
const int SERVO_UNLOCKED = 90;
const bool SHOW_DIGITS = true;   // false = show * instead of numbers

// ---------- Pins ----------
const byte SERVO_PIN = 10;
const byte RED_LED = 11;
const byte GREEN_LED = 12;
const byte BUZZER_PIN = 13;

// ---------- Keypad ----------
const byte ROWS = 4, COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {9, 8, 7, 6};
byte colPins[COLS] = {5, 4, 3, 2};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

Servo lockServo;
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ---------- States ----------
enum State { LOCKED, ENTERING, UNLOCKED, LOCKOUT };
State state = LOCKED;

String entered = "";
byte wrongAttempts = 0;
unsigned long stateStart = 0;
unsigned long lastKeyTime = 0;
int lastShownSec = -1;

void showLine(byte row, String text) {
  while (text.length() < 16) text += ' ';
  lcd.setCursor(0, row);
  lcd.print(text);
}

void showEntered() {
  String s = "";
  for (unsigned int i = 0; i < entered.length(); i++) {
    s += SHOW_DIGITS ? entered[i] : '*';
  }
  showLine(1, s);
}

void setState(State s) {
  state = s;
  stateStart = millis();
  lastShownSec = -1;

  switch (s) {
    case LOCKED:
      lockServo.write(SERVO_LOCKED);
      digitalWrite(RED_LED, HIGH);
      digitalWrite(GREEN_LED, LOW);
      entered = "";
      showLine(0, "LOCKED");
      showLine(1, "Code then #");
      Serial.println("State: LOCKED");
      break;
    case ENTERING:
      showLine(0, "ENTER CODE");
      showEntered();
      Serial.println("State: ENTERING");
      break;
    case UNLOCKED:
      lockServo.write(SERVO_UNLOCKED);
      digitalWrite(RED_LED, LOW);
      digitalWrite(GREEN_LED, HIGH);
      entered = "";
      wrongAttempts = 0;
      tone(BUZZER_PIN, 1500, 200);
      showLine(0, "UNLOCKED");
      showLine(1, "Welcome!");
      Serial.println("State: UNLOCKED");
      break;
    case LOCKOUT:
      lockServo.write(SERVO_LOCKED);
      digitalWrite(GREEN_LED, LOW);
      entered = "";
      tone(BUZZER_PIN, 400, 1000);
      showLine(0, "TOO MANY TRIES");
      Serial.println("State: LOCKOUT");
      break;
  }
}

void checkCode() {
  if (entered == PASSCODE) {
    setState(UNLOCKED);
  } else {
    wrongAttempts++;
    tone(BUZZER_PIN, 400, 300);
    Serial.print("Wrong code. Attempts: ");
    Serial.println(wrongAttempts);
    entered = "";
    if (wrongAttempts >= MAX_ATTEMPTS) {
      setState(LOCKOUT);
    } else {
      setState(LOCKED);
      showLine(0, "WRONG CODE");
      showLine(1, "Try again");
    }
  }
}

void handleKey(char key) {
  lastKeyTime = millis();
  tone(BUZZER_PIN, 1000, 50);

  if (key == '#') {
    checkCode();
  } else if (key == '*') {
    entered = "";
    setState(LOCKED);
  } else if (entered.length() < 8) {
    entered += key;
    if (state == LOCKED) setState(ENTERING);
    else showEntered();
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  lockServo.attach(SERVO_PIN);
  lcd.init();
  lcd.backlight();
  setState(LOCKED);
}

void loop() {
  unsigned long now = millis();
  char key = keypad.getKey();

  switch (state) {
    case LOCKED:
      if (key) handleKey(key);
      break;

    case ENTERING:
      if (key) handleKey(key);
      if (state == ENTERING && now - lastKeyTime >= ENTRY_TIMEOUT_MS) {
        setState(LOCKED);
      }
      break;

    case UNLOCKED:
      if (now - stateStart >= RELOCK_MS || key == '*') {
        setState(LOCKED);
      }
      break;

    case LOCKOUT:
      digitalWrite(RED_LED, (now / 250) % 2);
      {
        unsigned long elapsed = now - stateStart;
        if (elapsed >= LOCKOUT_MS) {
          wrongAttempts = 0;
          setState(LOCKED);
        } else {
          int remaining = (LOCKOUT_MS - elapsed) / 1000 + 1;
          if (remaining != lastShownSec) {
            lastShownSec = remaining;
            showLine(1, "Wait " + String(remaining) + "s");
          }
        }
      }
      break;
  }
}

// include the library code:
#include <Keypad.h>
#include <LiquidCrystal.h>

// initialize the library by associating any needed LCD interface pin
// with the arduino pin number it is connected to
const int rs = 2, en = 3, d4 = 4, d5 = 5, d6 = 6, d7 = 7;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

// Pin assignments
const int buzzerPin = A0;
const int pirPin = 8;

String inputCode = "";
String storedPIN = "1234";

// System states
bool isArmed = false;
bool disarmCountdown = false;
bool exitDelayActive = false;

unsigned long entryStartTime;
unsigned long exitStartTime;
const int entryDelay = 10000; // 15 seconds
const int exitDelay = 1000;  // 10 seconds

// Timing for buzzer
unsigned long lastBeepTime = 0;

// Keypad setup
const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {52, 50, 48, 46};
byte colPins[COLS] = {44, 42, 40, 38};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

void setup() {
  Serial.begin(9600);
  pinMode(pirPin, INPUT);
  pinMode(buzzerPin, OUTPUT);

  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("Enter PIN:");
}

void beep(int duration = 250) {
  tone(buzzerPin, 1000);
  delay(duration);
  noTone(buzzerPin);
}

void loop() {
  char key = keypad.getKey();
  if (key) {
    beep();
    handleKeyInput(key);
  }
  // Exit delay logic
  if (exitDelayActive) {
    unsigned long elapsed = millis() - exitStartTime;
    if (elapsed >= exitDelay) {
      isArmed = true;
      exitDelayActive = false;
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("System ARMED");
    } else {
      lcd.setCursor(0, 0);
      lcd.print("Arming: ");
      lcd.print((exitDelay - elapsed) / 1000);
      lcd.print("s    ");

      if (millis() - lastBeepTime >= 1000) {
        lastBeepTime = millis();
        beep(100);
      }
    }
  }

  // Entry delay logic
  if (disarmCountdown) {
    unsigned long elapsed = millis() - entryStartTime;
    int remaining = (entryDelay - elapsed) / 1000;

    if (elapsed >= entryDelay) {
      disarmCountdown = false;
      soundAlarm();
    } else {
      lcd.setCursor(0, 1);
      lcd.print("Motion! ");
      lcd.print(remaining);
      lcd.print("s    ");

      if (millis() - lastBeepTime >= 1000) {
        lastBeepTime = millis();
        beep(100);
      }
    }
  }

  checkForMotion();
}

void checkForMotion() {
  // PIR detection when armed
  lcd.setCursor(15,1);
  if (digitalRead(pirPin) == HIGH){
    lcd.print(1);
  } else {
    lcd.print(0);
  }
  if (isArmed && digitalRead(pirPin) == HIGH && !disarmCountdown) {
    disarmCountdown = true;
    entryStartTime = millis();
    lastBeepTime = 0;
    lcd.clear();
  }
  //pinMode(LED_BUILTIN, OUTPUT);
  //digitalWrite(LED_BUILTIN, HIGH);
  //delay(1000);
  //digitalWrite(LED_BUILTIN, LOW);
}

void handleKeyInput(char key) {
  if (key == '#') {
    checkPIN();
  } else if (key == '*') {
    inputCode = "";
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("PIN cleared");
  } else if (inputCode.length() < 4 && isDigit(key)) {
    inputCode += key;
    lcd.setCursor(0, 0);
    lcd.print("Code: ");
    lcd.print(inputCode);
    lcd.print("    ");
  }
}

void checkPIN() {
  if (inputCode == storedPIN) {
    // Disarm system in any state
    if (disarmCountdown || exitDelayActive || isArmed) {
      disarmCountdown = false;
      exitDelayActive = false;
      isArmed = false;
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("System DISARMED");
    } else {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Arming in 10s...");
      exitDelayActive = true;
      exitStartTime = millis();
      lastBeepTime = 0;
    }
  } else {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Wrong PIN!");
  }

  inputCode = "";
}

void soundAlarm() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("!! ALARM !!");
  for (int i = 0; i < 10; i++) {
    tone(buzzerPin, 2000);
    delay(200);
    noTone(buzzerPin);
    delay(200);
  }
}

void setCursorExample() {
    // set the cursor to (0,0):
  lcd.setCursor(0, 0);

  // print from 0 to 9:
  for (int thisChar = 0; thisChar < 10; thisChar++) {
    lcd.print(thisChar);
    delay(500);
  }

  // set the cursor to (16,1):
  lcd.setCursor(16, 1);
  // set the display to automatically scroll:
  lcd.autoscroll();
  // print from 0 to 9:
  for (int thisChar = 0; thisChar < 10; thisChar++) {
    lcd.print(thisChar);
    delay(500);
  }
  // turn off automatic scrolling
  lcd.noAutoscroll();
  // clear screen for the next loop:
  lcd.clear();
}

void turnOffDisplayExample(){
    // Turn off the display:
  lcd.noDisplay();
  delay(500);
  // Turn on the display:
  lcd.display();
  delay(500);
}

void setupSerialDisplayExample(){
    // initialize the serial communications:
  Serial.begin(9600);
}

void serialToDisplayExample(){
    // when characters arrive over the serial port...
  if (Serial.available()) {
    // wait a bit for the entire message to arrive
    delay(100);
    // clear the screen
    lcd.clear();
    // read all the available characters
    while (Serial.available() > 0) {
      // display each character to the LCD
      lcd.write(Serial.read());
    }
  }
}
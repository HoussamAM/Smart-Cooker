#include <LiquidCrystal.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

const int buttonPlusPin = A0;
const int buttonStartPin = A1;
const int buttonMinusPin = A2;
const int buzzerPin = 6;

const int ledGreen = 8;
const int ledYellow = 9;
const int ledRed = 10; // Stove simulation

float temperature = 0;
int gasMark = 0;
bool cooking = false;

unsigned long cookStart = 0;
unsigned long cookDuration = 0;
bool timerRunning = false;

int selectedMinutes = 1; // Default cook time

void setup() {
  Serial.begin(9600);
  lcd.begin(16, 2);

  pinMode(buttonPlusPin, INPUT_PULLUP);
  pinMode(buttonStartPin, INPUT_PULLUP);
  pinMode(buttonMinusPin, INPUT_PULLUP);

  pinMode(buzzerPin, OUTPUT);
  pinMode(ledGreen, OUTPUT);
  pinMode(ledYellow, OUTPUT);
  pinMode(ledRed, OUTPUT);

  digitalWrite(buzzerPin, LOW);
  digitalWrite(ledGreen, HIGH);
  digitalWrite(ledYellow, LOW);
  analogWrite(ledRed, 0); // Stove OFF

  lcd.clear();
}

void loop() {
  readButtons();

  if (Serial.available()) {
    String data = Serial.readStringUntil('\n');
    parseData(data);
  }

  lcd.setCursor(0, 0);
  lcd.print("GM:");
  lcd.print(gasMark);
  lcd.print(" Temp:");
  lcd.print((int)temperature);
  lcd.print("C");

  static bool doneDisplayed = false;

  if (timerRunning) {
    unsigned long elapsed = millis() - cookStart;

    if (elapsed >= cookDuration) {
      timerRunning = false;
      cooking = false;

      if (!doneDisplayed) {
        doneDisplayed = true;

        digitalWrite(ledYellow, LOW);
        digitalWrite(ledGreen, HIGH);
        analogWrite(ledRed, 0); // Stove OFF

        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("   Cooking Done!");
        lcd.setCursor(0, 1);
        lcd.print("    Enjoy :)");

        int melody[] = { 523, 659, 784, 1047, 784, 880, 1047, 1319 };
        int durations[] = { 300, 300, 300, 400, 300, 300, 400, 600 };

        for (int i = 0; i < 8; i++) {
          tone(buzzerPin, melody[i]);
          digitalWrite(ledYellow, HIGH);
          delay(durations[i]);
          noTone(buzzerPin);
          digitalWrite(ledYellow, LOW);
          delay(100);
        }

        delay(2000);
        lcd.clear();
      }
    } else {
      doneDisplayed = false;

      digitalWrite(ledGreen, LOW);
      digitalWrite(ledYellow, HIGH);

      int stoveBrightness = map(gasMark, 1, 9, 28, 255);
      analogWrite(ledRed, stoveBrightness);

      unsigned long timeLeft = cookDuration - elapsed;
      lcd.setCursor(0, 1);

      if (timeLeft >= 60000) {
        int minutes = timeLeft / 60000;
        lcd.print("Time Left: ");
        lcd.print(minutes);
        lcd.print(" min ");
      } else {
        int seconds = timeLeft / 1000;
        lcd.print("Time Left: ");
        lcd.print(seconds);
        lcd.print(" s ");
      }
    }
  } else {
    lcd.setCursor(0, 1);

    digitalWrite(ledGreen, HIGH);
    digitalWrite(ledYellow, LOW);
    analogWrite(ledRed, 0); // Stove OFF when idle

    if (!cooking) {
      lcd.print("Set Time: ");
      lcd.print(selectedMinutes);
      lcd.print(" min  ");
    } else {
      lcd.print("Cooking...");
    }
  }

  delay(200);
}

void readButtons() {
  static bool plusLast = HIGH;
  static bool startLast = HIGH;
  static bool minusLast = HIGH;

  bool plusNow = digitalRead(buttonPlusPin);
  bool startNow = digitalRead(buttonStartPin);
  bool minusNow = digitalRead(buttonMinusPin);

  if (plusLast == HIGH && plusNow == LOW) {
    selectedMinutes++;
    if (selectedMinutes > 120) selectedMinutes = 1;
  }

  if (minusLast == HIGH && minusNow == LOW) {
    selectedMinutes--;
    if (selectedMinutes < 1) selectedMinutes = 1;
  }

  if (startLast == HIGH && startNow == LOW) {
    if (!timerRunning) {
      cookDuration = selectedMinutes * 60000UL;
      cookStart = millis();
      timerRunning = true;
      cooking = true;
    } else {
      timerRunning = false;
      cooking = false;
    }
  }

  plusLast = plusNow;
  startLast = startNow;
  minusLast = minusNow;
}

void parseData(String data) {
  int tIndex = data.indexOf("TEMP:");
  int gIndex = data.indexOf(",GAS:");
  int cIndex = data.indexOf(",COOK:");

  if (tIndex != -1 && gIndex != -1 && cIndex != -1) {
    String tempStr = data.substring(tIndex + 5, gIndex);
    String gasStr = data.substring(gIndex + 5, cIndex);

    temperature = tempStr.toFloat();
    gasMark = gasStr.toInt();
  }
}

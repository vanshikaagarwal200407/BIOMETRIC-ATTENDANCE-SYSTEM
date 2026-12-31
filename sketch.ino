
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <RTClib.h>

#define GREEN_LED 6
#define RED_LED 7
#define BUZZER 15

#define VALID_BUTTON 16
#define INVALID_BUTTON 17

LiquidCrystal_I2C lcd(0x27, 16, 2);
RTC_DS1307 rtc;

void setup() {
  Serial.begin(115200);

  Wire.begin(4, 5);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  pinMode(VALID_BUTTON, INPUT_PULLUP);
  pinMode(INVALID_BUTTON, INPUT_PULLUP);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("SMART BIOMETRIC");
  lcd.setCursor(0, 1);
  lcd.print("ATTENDANCE SYS");

  delay(2000);

  if (!rtc.begin()) {
    lcd.clear();
    lcd.print("RTC not found");
    Serial.println("RTC not found!");
    while (true) delay(100);
  }

  if (!rtc.isrunning()) {
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }

  lcd.clear();
  lcd.print("Scan Fingerprint");
  lcd.setCursor(0, 1);
  lcd.print("System Ready");

  Serial.println("Biometric System Ready");
}

void showTime() {
  DateTime now = rtc.now();

  lcd.setCursor(0, 1);

  char timeText[17];

  snprintf(timeText, sizeof(timeText),
           "%02d:%02d:%02d",
           now.hour(), now.minute(), now.second());

  lcd.print(timeText);
  lcd.print("        ");
}

void validAttendance() {
  DateTime now = rtc.now();

  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(RED_LED, LOW);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Attendance Marked");

  lcd.setCursor(0, 1);
  lcd.print("ID: 001 ");

  char dateText[9];
  snprintf(dateText, sizeof(dateText),
           "%02d:%02d", now.hour(), now.minute());

  lcd.print(dateText);

  tone(BUZZER, 2000, 200);

  Serial.println("Recognised: Attendance Marked");

  delay(2500);

  digitalWrite(GREEN_LED, LOW);
  lcd.clear();
  lcd.print("Scan Fingerprint");
}

void invalidAttendance() {
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, HIGH);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Access Denied");

  lcd.setCursor(0, 1);
  lcd.print("Unknown User");

  tone(BUZZER, 500, 700);

  Serial.println("Unrecognised Fingerprint");

  delay(2000);

  digitalWrite(RED_LED, LOW);
  lcd.clear();
  lcd.print("Scan Fingerprint");
}

void loop() {

  if (digitalRead(VALID_BUTTON) == LOW) {
    delay(40);

    if (digitalRead(VALID_BUTTON) == LOW) {
      validAttendance();

      while (digitalRead(VALID_BUTTON) == LOW) {
        delay(10);
      }
    }
  }

  else if (digitalRead(INVALID_BUTTON) == LOW) {
    delay(40);

    if (digitalRead(INVALID_BUTTON) == LOW) {
      invalidAttendance();

      while (digitalRead(INVALID_BUTTON) == LOW) {
        delay(10);
      }
    }
  }

  static unsigned long lastUpdate = 0;

  if (millis() - lastUpdate >= 1000) {
    showTime();
    lastUpdate = millis();
  }
}

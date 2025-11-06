#include <Servo.h>
#include <LiquidCrystal.h>

// --- LCD Shield ---
LiquidCrystal lcd(8, 9, 4, 5, 6, 7);

// --- سروو ---
Servo myservo;
int angle = 0;
int step = 1; // جهت حرکت
bool isRunning = true; // وضعیت سروو (روشن/خاموش)

// --- ولوم ---
const int potPin = A1; 
int speedDelay = 20;

// --- تایمر ---
unsigned long previousMillis = 0;

// --- تابع خواندن دکمه از LCD Shield ---
int readButton() {
  int x = analogRead(A0);
  if (x < 50) return 1;     // Right
  else if (x < 195) return 2; // Up
  else if (x < 380) return 3; // Down
  else if (x < 555) return 4; // Left
  else if (x < 790) return 5; // Select
  else return 0;
}

void setup() {
  myservo.attach(3);
  lcd.begin(16, 2);
  lcd.print("Servo + LCD + Pot");
  delay(1500);
  lcd.clear();
}

void loop() {
  // --- خواندن ولوم ---
  int potValue = analogRead(potPin);
  speedDelay = map(potValue, 0, 1023, 5, 50); // سرعت بین 5 تا 50 میلی‌ثانیه

  // --- بررسی دکمه‌ها ---
  int button = readButton();
  if (button == 5) { // SELECT → توقف / ادامه
    isRunning = !isRunning;
    delay(300); // برای جلوگیری از چندبار کلیک شدن
  } 
  else if (button == 4) { // LEFT → تغییر جهت حرکت
    step = -step;
    delay(300);
  }

  // --- کنترل حرکت بدون delay ---
  unsigned long currentMillis = millis();
  if (isRunning && (currentMillis - previousMillis >= speedDelay)) {
    previousMillis = currentMillis;
    myservo.write(angle);
    angle += step;

    if (angle >= 180 || angle <= 0) {
      step = -step;
    }
  }

  // --- نمایش اطلاعات روی LCD ---
  lcd.setCursor(0, 0);
  lcd.print("Angle: ");
  lcd.print(angle);
  lcd.print("   ");

  lcd.setCursor(0, 1);
  lcd.print("Spd:");
  lcd.print(speedDelay);
  lcd.print("ms ");
  lcd.print(isRunning ? "ON " : "OFF");
}

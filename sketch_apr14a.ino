  

#include <Keypad.h>
#include <Wire.h> 
#include <LiquidCrystal_I2C.h>

// 1. إعداد الشاشة - العنوان الافتراضي غالبا 0x27
LiquidCrystal_I2C lcd(0x27, 16, 2); 

// 2. إعداد لوحة المفاتيح (Keypad)
const byte ROWS = 4; 
const byte COLS = 4; 
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {9, 8, 7, 6}; 
byte colPins[COLS] = {5, 4, 3, 2}; 

Keypad keypad = Keypad( makeKeymap(keys), rowPins, colPins, ROWS, COLS );

// 3. تعريف اللمبات
const int redLed = 10;
const int yellowLed = 11;
const int greenLed = 12;

String password = "";

void setup() {
  // تشغيل الشاشة
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("Enter Password:");
  
  // تشغيل اللمبات
  pinMode(redLed, OUTPUT);
  pinMode(yellowLed, OUTPUT);
  pinMode(greenLed, OUTPUT);
}

void loop() {
  char key = keypad.getKey();

  if (key) {
    if (key == '#') { // اضغطي شباك للتأكد
      analyzePassword(password);
      password = ""; 
    } else if (key == '*') { // اضغطي نجمة للمسح
      password = "";
      lcd.clear();
      lcd.print("Enter Password:");
      digitalWrite(redLed, LOW);
      digitalWrite(yellowLed, LOW);
      digitalWrite(greenLed, LOW);
    } else {
      password += key;
      lcd.setCursor(password.length() - 1, 1);
      lcd.print('*'); // إظهار نجوم للخصوصية
    }
  }
}

void analyzePassword(String pass) {
  lcd.clear();
  lcd.setCursor(0,0);
  
  int score = 0;
  if (pass.length() >= 8){score++;} 
  
  bool hasNum = false;
  for (int i = 0; i < pass.length(); i++) {
    if (isDigit(pass[i])) hasNum = true;
  }
  if (hasNum) score++;

  digitalWrite(redLed, LOW);
  digitalWrite(yellowLed, LOW);
  digitalWrite(greenLed, LOW);

  if (pass.length() < 5) {
    lcd.print("Status: Danger");
    digitalWrite(redLed, HIGH);
  } else if (score == 1) {
    lcd.print("Status: Weak");
    digitalWrite(redLed, HIGH);
  } else if (score == 2) {
    lcd.print("Status: Medium");
    digitalWrite(yellowLed, HIGH);
  } else {
    lcd.print("Status: Strong");
    digitalWrite(greenLed, HIGH);
  }
}


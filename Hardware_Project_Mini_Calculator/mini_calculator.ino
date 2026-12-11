#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>

// Initialize 16x2 I2C LCD (Common addresses: 0x27 or 0x3F)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// 4x4 Keypad Configuration
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1', '2', '3', '+'},
  {'4', '5', '6', '-'},
  {'7', '8', '9', '*'},
  {'C', '0', '=', '/'}
};

// Arduino Digital Pins connected to Keypad Rows & Columns
byte rowPins[ROWS] = {9, 8, 7, 6}; 
byte colPins[COLS] = {5, 4, 3, 2}; 

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// Calculator State Variables
String num1 = "";
String num2 = "";
char op = '\0';
bool secondNumber = false;
bool resultDisplayed = false;

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Mini Calculator");
  lcd.setCursor(0, 1);
  lcd.print("Ready...");
  delay(1500);
  lcd.clear();
}

void loop() {
  char key = keypad.getKey();
  if (!key) return;

  // Clear / Reset Calculator
  if (key == 'C') {
    resetCalculator();
    return;
  }

  // Handle Digit Input (0-9)
  if (key >= '0' && key <= '9') {
    if (resultDisplayed) {
      resetCalculator();
    }
    if (!secondNumber) {
      num1 += key;
    } else {
      num2 += key;
    }
    updateDisplay();
  }
  // Handle Operator Input (+, -, *, /)
  else if (key == '+' || key == '-' || key == '*' || key == '/') {
    if (num1.length() > 0 && !secondNumber) {
      op = key;
      secondNumber = true;
      resultDisplayed = false;
      updateDisplay();
    }
  }
  // Handle Equals (=) Calculation
  else if (key == '=') {
    if (num1.length() > 0 && num2.length() > 0 && op != '\0') {
      calculateResult();
    }
  }
}

void updateDisplay() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(num1);
  if (op != '\0') {
    lcd.print(" ");
    lcd.print(op);
    lcd.print(" ");
    lcd.print(num2);
  }
}

void calculateResult() {
  double n1 = num1.toDouble();
  double n2 = num2.toDouble();
  double res = 0.0;

  lcd.setCursor(0, 1);

  if (op == '/' && n2 == 0) {
    lcd.print("Error: Div by 0");
    resultDisplayed = true;
    return;
  }

  switch (op) {
    case '+': res = n1 + n2; break;
    case '-': res = n1 - n2; break;
    case '*': res = n1 * n2; break;
    case '/': res = n1 / n2; break;
  }

  lcd.print("= ");
  // Print as integer if there is no decimal remainder
  if (res == (long)res) {
    lcd.print((long)res);
  } else {
    lcd.print(res, 4);
  }

  resultDisplayed = true;
}

void resetCalculator() {
  num1 = "";
  num2 = "";
  op = '\0';
  secondNumber = false;
  resultDisplayed = false;
  lcd.clear();
}

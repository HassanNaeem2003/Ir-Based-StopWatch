/****************************************************
 * Project: IR Stopwatch / Lap Timer
 * Description: Measures time between two IR sensors (start/finish)
 * Components:
 * - Arduino Uno
 * - 2 IR Sensors
 * - Push Button (reset)
 * - 16x2 LCD
 ****************************************************/

#include <LiquidCrystal.h>

const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

const int irStart = 8;
const int irFinish = 9;
const int buttonPin = 7;

bool timerRunning = false;
unsigned long startTime = 0;
unsigned long elapsedTime = 0;

void setup() {
  Serial.begin(9600);
  lcd.begin(16,2);

  pinMode(irStart, INPUT);
  pinMode(irFinish, INPUT);
  pinMode(buttonPin, INPUT_PULLUP);

  lcd.print("IR Stopwatch");
  lcd.setCursor(0,1);
  lcd.print("Waiting Start");
}

void loop() {
  // Start timing when IR start is triggered
  if(digitalRead(irStart) == HIGH && !timerRunning){
    timerRunning = true;
    startTime = millis();
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Timer Started!");
    Serial.println("Timer Started!");
    delay(200); // debounce
  }

  // Stop timing when IR finish is triggered
  if(digitalRead(irFinish) == HIGH && timerRunning){
    elapsedTime = millis() - startTime;
    timerRunning = false;

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Lap Time:");
    lcd.setCursor(0,1);
    lcd.print(elapsedTime);
    lcd.print(" ms     ");

    Serial.print("Lap Time: ");
    Serial.println(elapsedTime);
    delay(500);
  }

  // Reset timer with button
  if(digitalRead(buttonPin) == LOW){
    timerRunning = false;
    elapsedTime = 0;
    lcd.clear();
    lcd.print("Timer Reset");
    Serial.println("Timer Reset");
    delay(500);
  }
}

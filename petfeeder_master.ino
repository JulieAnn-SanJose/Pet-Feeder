#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int trigPin1 = 10;
const int echoPin1 = 9;
const int trigPin2 = 2;
const int echoPin2 = 3;

void setup() {
  Serial.begin(9600);
  lcd.begin(16, 2);
  lcd.backlight();
  Wire.begin(); // Start I2C as master

  pinMode(trigPin1, OUTPUT);
  pinMode(echoPin1, INPUT);
  pinMode(trigPin2, OUTPUT);
  pinMode(echoPin2, INPUT);
}

void loop() {
  // Read distance from first ultrasonic sensor
  digitalWrite(trigPin1, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin1, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin1, LOW);
  long duration1 = pulseIn(echoPin1, HIGH);
  int distance1 = duration1 * 0.034 / 2;

  // Read distance from second ultrasonic sensor
  digitalWrite(trigPin2, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin2, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin2, LOW);
  long duration2 = pulseIn(echoPin2, HIGH);
  int distance2 = duration2 * 0.034 / 2;

  // Send distances to slave
  Wire.beginTransmission(8); // Address of the slave
  Wire.write(distance1);      // Send first distance
  Wire.write(distance2);      // Send second distance
  Wire.endTransmission();

  // Display distances on the LCD
  lcd.setCursor(0, 0);
  lcd.print("D1: ");
  lcd.print(distance1);
  lcd.print(" cm");

  lcd.setCursor(0, 1);
  lcd.print("D2: ");
  lcd.print(distance2);
  lcd.print(" cm");

  delay(1000);
}
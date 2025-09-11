#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2); // Common I2C address for 16x2 LCD
const int led1 = 3;         // LED pin
const int buzzerPin = 9;    // Use a PWM-capable pin for buzzer

int receivedDistance1 = 0;
int receivedDistance2 = 0;

void setup() {
  Serial.begin(9600);
  lcd.begin(16, 2);
  lcd.backlight();
  
  Wire.begin(8); // Start I2C as slave with address 8
  Wire.onReceive(receiveEvent); // Register event for receiving data
  
  pinMode(led1, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
}

void loop() {
  // Clear the LCD before displaying new data
  lcd.clear();

  // Control the buzzer based on the first sensor's distance
  lcd.setCursor(0, 0);
  if (receivedDistance1 >= 15) {
    lcd.print("Sensor 1: ubos ");
    tone(buzzerPin, 1000); // Generate sound at 1000 Hz
  } else {
    lcd.print("Sensor 1: puno");
    noTone(buzzerPin); // Stop the sound
  }

  // Control the LED based on the second sensor's distance
  lcd.setCursor(0, 1);
  if (receivedDistance2 <= 15) {
    lcd.print("Sensor 2: gutom ");
    int brightness = map(receivedDistance2, 0, 15, 255, 0); // Map distance to brightness
    analogWrite(led1, brightness); // Set LED brightness
  } else {
    lcd.print("Sensor 2: busog ");
    analogWrite(led1, 0); // Turn off LED
  }

  delay(5000); // Reduced delay for more responsive updates
}

// Function to receive data from master
void receiveEvent(int howMany) {
  // Ensure at least two bytes are received
  if (howMany >= 2) {
    receivedDistance1 = Wire.read(); // Read first distance value
    receivedDistance2 = Wire.read(); // Read second distance value
  }
}

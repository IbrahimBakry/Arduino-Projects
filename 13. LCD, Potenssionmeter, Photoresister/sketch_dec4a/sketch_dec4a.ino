#include <LiquidCrystal.h>

LiquidCrystal lcd(12, 11, 7, 6, 5, 4);

void setup() {
  lcd.begin(16, 2);
  
  // Start with clearing
  lcd.clear();
  
  // Slowly build up text
  delay(500);
  lcd.setCursor(0, 0);
  lcd.print("H");
  delay(300);
  lcd.print("U");
  delay(300);
  lcd.print("D");
  delay(300);
  lcd.print("A");
  
  // Second line
  delay(500);
  lcd.setCursor(0, 1);
  lcd.print("Testing LCD...");
  
  delay(2000);
  
  // Show different brightness levels
  lcd.clear();
}

void loop() {
  static int counter = 0;
  
  lcd.setCursor(0, 0);
  lcd.print("Test: ");
  lcd.print(counter);
  
  lcd.setCursor(0, 1);
  // Progress bar
  int bars = (counter % 16) + 1;
  for(int i = 0; i < 16; i++) {
    if(i < bars) {
      lcd.write(255);  // Solid block
    } else {
      lcd.print(" ");
    }
  }
  
  counter++;
  delay(3000);
}
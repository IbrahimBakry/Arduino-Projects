int pins[8] = {2,3,4,5,6,7,8,9};
byte numbers[10] = { 
  B11111100,  // 0
  B01100000,  // 1
  B11011010,  // 2
  B11110010,  // 3
  B01100110,  // 4
  B10110110,  // 5
  B10111110,  // 6
  B11100000,  // 7
  B11111110,  // 8
  B11110110   // 9
};

int pindigits[4] = {9,10,11,12};

int displayDigits[4] = {0, 0, 0, 0};  // Store what to show on each digit
int currentDigit = 0;
unsigned long previousTime = 0;
int counter = 0;

void setup() {
  // Initialize segment pins
  for(int i = 0; i < 8; i++) {
    pinMode(pins[i], OUTPUT);
  }
  
  // Initialize digit pins
  for(int j = 0; j < 4; j++) {
    pinMode(pindigits[j], OUTPUT);  
    digitalWrite(pindigits[j], HIGH);  // Turn OFF all digits initially
  }
  
  // Initialize display numbers (you can change these)
  displayDigits[0] = 1;  // First digit shows 1
  displayDigits[1] = 2;  // Second digit shows 2  
  displayDigits[2] = 3;  // Third digit shows 3
  displayDigits[3] = 4;  // Fourth digit shows 4
}

void loop() {
  // Update counter every second (optional - for demonstration)
  if(millis() - previousTime >= 1000) {
    previousTime = millis();
    counter = (counter + 1) % 10000;  // Count from 0000 to 9999
    
    // Update each digit with the counter value
    displayDigits[0] = (counter / 1000) % 10;      // Thousands
    displayDigits[1] = (counter / 100) % 10;       // Hundreds
    displayDigits[2] = (counter / 10) % 10;        // Tens
    displayDigits[3] = counter % 10;               // Units
  }
  
  // Multiplex the display - show one digit at a time very fast
  multiplexDisplay();
}

void multiplexDisplay() {
  // Turn OFF all digits first
  for(int i = 0; i < 4; i++) {
    digitalWrite(pindigits[i], HIGH);
  }
  
  // Show the number for current digit
  showNumber(displayDigits[currentDigit]);
  
  // Turn ON only the current digit
  digitalWrite(pindigits[currentDigit], LOW);
  
  // Move to next digit
  currentDigit = (currentDigit + 1) % 4;
  
  // Small delay for persistence of vision
  delay(3);
}

void showNumber(int num) {
  for(int i = 0; i < 8; i++) {
    if(bitRead(numbers[num], 7 - i) == 1) {
      digitalWrite(pins[i], HIGH);
    } else {
      digitalWrite(pins[i], LOW);
    }
  }
}
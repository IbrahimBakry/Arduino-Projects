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
int number = 0;

int pindigits[4] = {9,10,11,12};
int digit = 0;

void setup() {
  for(int i = 0; i < 8; i++)
    pinMode(pins[i], OUTPUT);
    
  for(int j = 0; j < 4; j++) {
    pinMode(pindigits[j], OUTPUT);  
    digitalWrite(pindigits[j], HIGH);  // Turn OFF all digits initially
  }
}

void loop() {
  number = (number + 1) % 10;
  
  // Turn OFF all digits first
  for(int i = 0; i < 4; i++)
    digitalWrite(pindigits[i], HIGH);
    
  // Select random digit and turn it ON
  digit = random(0, 4);
  digitalWrite(pindigits[digit], LOW);
  
  showNumber(number);
  delay(1000);  // Reduced delay for better visibility
}

void showNumber(int num) {
  for(int i = 0; i < 8; i++) {  // Changed to 8 for all segments
    if(bitRead(numbers[num], 7 - i) == 1) {  // No semicolon!
      digitalWrite(pins[i], HIGH);
    } else {
      digitalWrite(pins[i], LOW);
    }
  }
}
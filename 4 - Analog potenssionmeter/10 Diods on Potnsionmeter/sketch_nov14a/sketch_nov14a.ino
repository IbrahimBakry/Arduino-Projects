const int PA0 = A0;  // Analog pin A0
int varA0 = 0;

const int pinsled[10] = {4,5,6,7,8,9,10,11,12,13};
int varpin = 0;

void setup() {
  Serial.begin(9600);  // Add serial monitor for debugging
  
  // Initialize LED pins
  for (int i=0; i<10; i++) {
    pinMode(pinsled[i], OUTPUT);
    digitalWrite(pinsled[i], LOW);
  }
  
  Serial.println("LED Bar Graph Started");
}

void loop() {
  varA0 = analogRead(PA0);  // Read analog value (0-1023)
  varpin = map(varA0, 0, 1023, 0, 10);
  
  // Debug output
  Serial.print("Analog: ");
  Serial.print(varA0);
  Serial.print(" | LEDs to light: ");
  Serial.println(varpin);
  
  // Control LEDs
  for (int i=0; i<10; i++) {
    if (i < varpin) {
      digitalWrite(pinsled[i], HIGH);
    } else {
      digitalWrite(pinsled[i], LOW);
    }
  }
  
  delay(100);  // Small delay for stability
}
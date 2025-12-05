const int leds[8] = {4,5,6,7,8,9,10,11}; 
const int sens = A0;
int val = 0;                    // ⭐ CHANGED: removed 'const'
const int sens_max = 600;
const int sens_min = 10; 

void setup() {
  for(int i = 0; i < 8; i++) {
    pinMode(leds[i], OUTPUT);
  }
  Serial.begin(9600);           // ⭐ ADDED: for debugging
}

void loop() {
  val = analogRead(sens);       // ⭐ NOW WORKS: val is not const
  
  // Debug output to see values
  Serial.print("Raw: ");
  Serial.print(val);
  
  val = map(val, sens_min, sens_max, 8, 0);
  val = constrain(val, 0, 8);
  
  Serial.print(" Mapped: ");
  Serial.println(val);
  
  for(int i = 1; i <= 8; i++) {  // ⭐ CHANGED: i<=8 instead of i<9
    if(i <= val) {
      digitalWrite(leds[i-1], HIGH);
    } else {
      digitalWrite(leds[i-1], LOW);    
    }
  }
  
  delay(50);  // ⭐ ADDED: small delay for stability
}
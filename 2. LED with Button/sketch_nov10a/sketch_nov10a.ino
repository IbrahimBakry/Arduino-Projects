const int LED = 10;
const int Button = 2;

void setup() {
  // put your setup code here, to run once:
  pinMode(LED, OUTPUT);
  pinMode(Button, INPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  if (digitalRead(Button) == HIGH)  
  {
      digitalWrite(LED, LOW);
  }
  else
  {
      digitalWrite(LED, HIGH);
  }
}
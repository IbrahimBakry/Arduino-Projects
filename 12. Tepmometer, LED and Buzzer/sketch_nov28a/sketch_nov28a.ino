const int RED = 11;
const int GREEN = 10;
const int BLUE = 9;
const int BUZZER = 8;
int TERMOMETER = A0;

int val = 0;
int MIN_T = 20;
int MAX_T = 30;

void setup() {
  // put your setup code here, to run once:
pinMode(RED,OUTPUT);
pinMode(GREEN,OUTPUT);
pinMode(BLUE,OUTPUT);
pinMode(BUZZER,OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
double val = analogRead(TERMOMETER);
double voltage= val*5/1024;
double temp = voltage*100 - 273.15;
Serial.print(" temp =   ");
Serial.println(temp);
if(temp < MIN_T)
  setRGB(0,0,1);
else if(temp > MIN_T)
  setRGB(1,0,0);
else
  setRGB(1,0,0);
delay(1000);
}L

void setRGB(int r, int g, int b)
{
  digitalWrite(RED,r);
  digitalWrite(GREEN,g);
  digitalWrite(BLUE,b);  
}




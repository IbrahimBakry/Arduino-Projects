const int RED = 11;
const int GREEN = 10;
const int BLUE = 9;

int red;
int green;
int blue;

void setup() {
  // put your setup code here, to run once:
  pinMode(RED,OUTPUT);
  pinMode(GREEN,OUTPUT);
  pinMode(BLUE,OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  red=255; green=0; blue=0;
  for(green=0;green<255;green++)
    setRGB(red,green,blue);
  for(red=255;red>=0;red--)
    setRGB(red,green,blue);
  for(blue=0;blue<255;blue++)
    setRGB(red,green,blue);
  for(green=255;green>=0;green--)
    setRGB(red,green,blue);
  for(red=0;red<255;red++)
    setRGB(red,green,blue);
  delay(10);
}

void setRGB(int r, int g, int b)
{
  analogWrite(RED,r);
  analogWrite(GREEN,g);
  analogWrite(BLUE,b);
  delay(10);
}


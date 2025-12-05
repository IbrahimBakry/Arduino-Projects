int pins[7] = {2,3,4,5,6,7,8};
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

void setup() {
  // put your setup code here, to run once:
for(int i=0;i<7;i++)
{
  pinMode(pins[i],OUTPUT);
}
}

void loop() {
  // put your main code here, to run repeatedly:
showNumber(number);
delay(1000);
number = (number+1)%10;
}

void showNumber(int num)
{
  for(int i=0;i<7;i++)
    {
      if(bitRead(numbers[num],7-i)==HIGH)
        digitalWrite(pins[i],HIGH);
      else
        digitalWrite(pins[i],LOW);      
    }
}
// Подключение библиотеки SPI
#include <SPI.h>

// пин SS (Slave Select)
int pin_spi_ss = 8;

// значения для вывода цифр 0-9 (7-segment patterns)
byte numbers[10] = {
  B11111100, // 0
  B01100000, // 1
  B11011010, // 2
  B11110010, // 3 - Fixed this value
  B01100110, // 4
  B10110110, // 5 - Fixed this value
  B10111110, // 6 - Fixed this value
  B11100000, // 7
  B11111110, // 8
  B11110110  // 9 - Fixed this value
};

// переменные для хранения значений
int number = 0;
int number1 = 0;
int number2 = 0;

// пины для управления разрядами (цифрами) семисегментного индикатора
int pindigits[4] = {4, 5, 6, 7};

// переменная для хранения текущего разряда
int digit = 0;

// переменная для измерения времени
unsigned long millis1 = 0;

void setup() {
  SPI.begin();
  
  // Сконфигурировать контакты как выходы
  pinMode(pin_spi_ss, OUTPUT);
  digitalWrite(pin_spi_ss, HIGH); // Деактивировать SPI
  
  // Настроить пины разрядов как выходы и выключить их
  for(int i = 0; i < 4; i++) {
    pinMode(pindigits[i], OUTPUT);
    digitalWrite(pindigits[i], HIGH); // HIGH выключает разряд (common cathode)
  }
}

void loop() {
  // Обновление счетчика каждые 100 мс
  if(millis() - millis1 >= 100) {
    millis1 = millis();
    number = number + 1;
    if(number == 10000)
      number = 0;
  }
  
  number1 = number;
  
  // Последовательный вывод всех 4 цифр
  for(int i = 0; i < 4; i++) {
    // Извлечь последнюю цифру
    number2 = number1 % 10;
    number1 = number1 / 10;
    
    // Выключить все разряды
    for(int j = 0; j < 4; j++) {
      digitalWrite(pindigits[j], HIGH);
    }
    
    // Показать цифру на текущем разряде
    showNumber(number2, i);
    
    // Включить текущий разряд
    digitalWrite(pindigits[i], LOW);
    
    // Задержка для мультиплексирования
    delay(1);
  }
}

// функция вывода цифры на семисегментный индикатор
void showNumber(int num, int dig) {
  byte maska;
  
  // Добавить точку для определенного разряда (например, для второго разряда)
  if(dig == 1) 
    maska = B00000001; // Включить точку
  else 
    maska = B00000000; // Без точки
  
  // Активировать передачу по SPI
  digitalWrite(pin_spi_ss, LOW);
  
  // Отправить данные (цифра + точка)
  SPI.transfer(numbers[num] | maska);
  
  // Завершить передачу
  digitalWrite(pin_spi_ss, HIGH);
}
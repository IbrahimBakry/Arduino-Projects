int light;    // переменная для хранения данных фоторезистора

void setup()
{
    Serial.begin(9600);  // инициализация последовательного порта на скорости 9600 бод
    Serial.println("Фоторезистор - начальные измерения:");
}

void loop()
{
    light = analogRead(A0);  // чтение данных с аналогового пина A0 (0-1023)
    
    Serial.print("Освещенность: ");
    Serial.println(light);   // вывод данных в монитор порта
    
    Serial.
    // Добавляем визуальную индикацию в мониторе
    if (light > 800) {
        Serial.println("✅ Очень ярко");
    } else if (light > 500) {
        Serial.println("☀️ Ярко");
    } else if (light > 200) {
        Serial.println("⛅ Средняя освещенность");
    } else {
        Serial.println("🌙 Темно");
    }
    
    delay(1000);  // задержка 1 секунда для удобства чтения
}
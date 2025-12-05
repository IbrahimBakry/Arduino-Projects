// подключить динамик к pin 8
int speakerPin = 8;

// MELODY - МАССИВ НОТ И МАССИВ ДЛИТЕЛЬНОСТЕЙ
char melody[] = {
  'G','G','G','E','H',
  'G','E','H','G','*',
  'd','d','d','e','H',
  'T','E','H','F',
  'g','G','G','g','t','e',
  's','s','s','*','U','r','c','B',
  'H','A','H','*','E','T','E','F',
  'H','G','H','d',
  'g','G','G','g','t','f',
  's','s','s','*','U','r','c','B',
  'H','A','H','*','E','T','E','H',
  'G','E','H','G',
  '%','%'
};

int beats[] = {
  8,8,8,6,2,
  8,6,2,8,8,
  8,8,8,6,2,
  8,6,2,16,
  8,6,2,8,6,2,
  2,2,4,4,2,8,6,2,
  2,2,4,4,2,8,6,2,
  8,6,2,16,
  8,6,2,8,6,2,
  2,2,4,4,2,8,6,2,
  2,2,4,4,2,8,6,2,
  8,6,2,16,
  64,64
};

// темп воспроизведения, ноты, длительности
int tempo, notes, beats_val;

// процедура проигрыша ноты
void playNote(char note, int duration) {
  // массив для наименований нот в пределах двух октав
  char names[] = {
    'C','r','d','s','e','f','t','g','u','a','b',
    'h','C','R','D','S','E','F','T','G','U','A','B','H','%'
  };
  
  // массив частот нот (в герцах)
  int tones[] = {
    261,277,293,311,329,349,370,392,415,440,466,
    494,523,554,587,622,659,698,740,784,830,880,932,988,0
  };
  
  // проиграть тон, соответствующий ноте
  for (int i = 0; i < sizeof(names); i++) {
    if (names[i] == note) {
      if (tones[i] == 0) {
        noTone(speakerPin); // тишина для '%'
      } else {
        tone(speakerPin, tones[i], duration);
      }
      break;
    }
  }
}

void setup() {
  pinMode(speakerPin, OUTPUT);
  tempo = 50; // скорость воспроизведения мелодии
}

void loop() {
  for (int i = 0; i < sizeof(melody); i++) {
    notes = melody[i];
    beats_val = beats[i];
    
    if (notes == '*') {
      // пауза
      noTone(speakerPin);
      delay(beats_val * tempo);
    } else if (notes == '%') {
      // специальная пауза или конец
      noTone(speakerPin);
      delay(beats_val * tempo);
    } else {
      playNote(notes, beats_val * tempo);
    }
    
    // небольшая пауза между нотами для четкости
    delay(tempo / 2);
  }
  
  // Пауза перед повторением мелодии
  delay(2000);
}
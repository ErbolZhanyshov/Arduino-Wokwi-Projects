const int ledler[8] = {4, 5, 6, 7, 8, 9, 10, 11};
const int intButonPin = 2;    // INT0 kesme pini (pull-down) -> HEMEN sifirlar
const int normalButonPin = 3; // Normal buton pini (pull-down) -> Belirli sure sonra komple sifirlar

volatile byte binarySayac = 0;
volatile bool kesmeSifirla = false;

bool normalSifirlamaAktif = false;
unsigned long normalBasimMs = 0;
unsigned long sonSayacMs = 0;

const unsigned long sayimAraligi = 500;      
const unsigned long normalGecikme = 2000;     


void tumPinleriSifirla() {
  binarySayac = 0;
  for (int i = 0; i < 8; i++) {
    digitalWrite(ledler[i], LOW);
  }
}

void kesmeISR() {
  binarySayac = 0;
  kesmeSifirla = true;
}

void setup() {
  for (int i = 0; i < 8; i++) {
    pinMode(ledler[i], OUTPUT);
    digitalWrite(ledler[i], LOW);
  }

  pinMode(intButonPin, INPUT);
  pinMode(normalButonPin, INPUT);

  attachInterrupt(digitalPinToInterrupt(intButonPin), kesmeISR, RISING);
  sonSayacMs = millis();
}

void loop() {
  unsigned long simdi = millis();

  // 1. INTERRUPT BUTONU: Hemen sifirla
  if (kesmeSifirla) {
    noInterrupts();
    kesmeSifirla = false;
    normalSifirlamaAktif = false;
    sonSayacMs = simdi;
    interrupts();

    tumPinleriSifirla();
    return;
  }

  // 2. NORMAL BUTON: Basildiginda zamanlayiciyi baslat, sure dolunca komple sifirla
  if (digitalRead(normalButonPin) == HIGH && !normalSifirlamaAktif) {
    normalSifirlamaAktif = true;
    normalBasimMs = simdi;
  }

  if (normalSifirlamaAktif) {
    if (simdi - normalBasimMs >= normalGecikme) {
      normalSifirlamaAktif = false;
      sonSayacMs = simdi;
      tumPinleriSifirla();
    }
  }

  // 3. BINARY SAYAC (5 saniyede bir 1 artar)
  if (simdi - sonSayacMs >= sayimAraligi) {
    sonSayacMs = simdi;
    binarySayac++;
  }

  // Normal gecikme beklenirken mevcut sayaci LED'lere yaz
  if (!normalSifirlamaAktif) {
    for (int i = 0; i < 8; i++) {
      digitalWrite(ledler[i], (binarySayac >> i) & 0x01);
    }
  }
}
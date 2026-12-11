#include <TimerOne.h>

const int BUTTON_PIN = 8; // Harici Pull-Down buton pini
const int GREEN_LED  = 6; // Sayma sırasında yanan Yeşil LED
const int RED_LED    = 7; // 3 saniyelik bekleme sırasında yanan Kırmızı LED

volatile int saat = 0;
volatile int dakika = 0;
volatile int saniye = 0;
volatile bool tickFlag = false;

volatile bool waiting3Sec = false;
volatile unsigned long resetStartMillis = 0;
volatile unsigned long lastButtonMillis = 0;

const unsigned long waitDuration = 3000;   // 3 saniye bekleme
const unsigned long debounceDelay = 200;   // Buton ark önleme

void timerISR() {
  if (waiting3Sec) {
    return; // 3 saniyelik bekleme süresince saat ilerlemez
  }

  saniye++;
  if (saniye >= 60) {
    saniye = 0;
    dakika++;
    if (dakika >= 60) {
      dakika = 0;
      saat++;
      if (saat >= 12) { // 12'lik ileri saat düzeni (00..11)
        saat = 0;
      }
    }
  }
  tickFlag = true;
}

void seriPortYazdir(int h, int m, int s) {
  char buffer[9]; // "HH:MM:SS\0"
  snprintf(buffer, sizeof(buffer), "%02d:%02d:%02d", h, m, s);
  Serial.println(buffer);
}

void setLedState(bool isWaiting) {
  if (isWaiting) {
    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);
  } else {
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RED_LED, LOW);
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(BUTTON_PIN, INPUT); // Harici Pull-Down buton
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  setLedState(false); // Başlangıçta Yeşil LED aktif
  seriPortYazdir(0, 0, 0);

  Timer1.initialize(1000000); // 1 saniye kesme
  Timer1.attachInterrupt(timerISR);
}

void loop() {
  unsigned long now = millis();

  // Butona basıldığında 3 saniyelik kırmızı bekleme modunu başlat
  if (!waiting3Sec && digitalRead(BUTTON_PIN) == HIGH && (now - lastButtonMillis > debounceDelay)) {
    lastButtonMillis = now;
    noInterrupts();
    waiting3Sec = true;
    resetStartMillis = now;
    interrupts();

    setLedState(true);
    Serial.println("Butona basildi -> 3 saniye bekleniyor (Kirmizi LED aktif)...");
  }

  // 3 saniye dolduğunda 00:00:00'a sıfırla ve yeşil LED ile saymaya dön
  bool finishedWait = false;
  noInterrupts();
  if (waiting3Sec && (now - resetStartMillis >= waitDuration)) {
    waiting3Sec = false;
    saat = 0;
    dakika = 0;
    saniye = 0;
    tickFlag = false;
    finishedWait = true;
  }
  interrupts();

  if (finishedWait) {
    setLedState(false);
    Serial.println("3 saniye tamamlandi -> Sayac 00:00:00'dan yeniden basliyor (Yesil LED aktif):");
    seriPortYazdir(0, 0, 0);
  }

  // Normal 1 saniyelik saat çıktısı
  bool shouldPrint = false;
  int hCopy, mCopy, sCopy;

  noInterrupts();
  if (!waiting3Sec && tickFlag) {
    tickFlag = false;
    hCopy = saat;
    mCopy = dakika;
    sCopy = saniye;
    shouldPrint = true;
  }
  interrupts();

  if (shouldPrint) {
    seriPortYazdir(hCopy, mCopy, sCopy);
  }
}
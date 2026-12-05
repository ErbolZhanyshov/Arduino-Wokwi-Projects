#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 oled(128, 64, &Wire, -1);

#define MAX7219_DIN    11
#define MAX7219_CS     10
#define MAX7219_CLK    13

#define BUZZER_PIN     9
#define BTN_UP         2
#define BTN_DOWN       3
#define BTN_CONFIRM    4

enum GameState { STATE_MENU, STATE_PLAYING, STATE_GAMEOVER };
GameState currentState = STATE_MENU;

const int TOTAL_GAMES = 3;
int selectedGame = 0;
const char* gameNames[TOTAL_GAMES] = {
  "1. Muzik Ritmi",
  "2. Uzay Gemisi",
  "3. Hedef Yakala"
};

byte displayBuffer[4][8];

int score = 0;
int highScore[TOTAL_GAMES] = {0, 0, 0};
unsigned long lastMoveTime = 0;
int gameSpeed = 200;

// Oyun 1: Muzik Ritmi
int noteX = 31;
int noteY = 3;
bool confirmReleased = true;

// Oyun 2: Uzay Gemisi
int obstacles[8];
int playerY = 3;

// Oyun 3: Hedef Yakala
int targetX = 15;
int targetY = 3;
int hunterY = 4;
unsigned long targetTimer = 0;

void max7219_write(byte reg, byte data) {
  digitalWrite(MAX7219_CS, LOW);
  for (int i = 0; i < 4; i++) {
    shiftOut(MAX7219_DIN, MAX7219_CLK, MSBFIRST, reg);
    shiftOut(MAX7219_DIN, MAX7219_CLK, MSBFIRST, data);
  }
  digitalWrite(MAX7219_CS, HIGH);
}

void initMatrixHardware() {
  pinMode(MAX7219_DIN, OUTPUT);
  pinMode(MAX7219_CS, OUTPUT);
  pinMode(MAX7219_CLK, OUTPUT);
  digitalWrite(MAX7219_CS, HIGH);

  max7219_write(0x09, 0x00); // Decode mode: off
  max7219_write(0x0A, 0x03); // Intensity
  max7219_write(0x0B, 0x07); // Scan limit: all 8 rows
  max7219_write(0x0C, 0x01); // Normal operation
  max7219_write(0x0F, 0x00); // Display test: off

  for (int r = 1; r <= 8; r++) {
    max7219_write(r, 0x00);
  }
}

void setPixelBuffer(int x, int y, boolean state) {
  if (x < 0 || x > 31 || y < 0 || y > 7) return;
  int deviceIndex = x / 8;
  int localX = x % 8;
  if (state) displayBuffer[deviceIndex][y] |= (1 << (7 - localX));
  else       displayBuffer[deviceIndex][y] &= ~(1 << (7 - localX));
}

void flushBufferToMatrix() {
  for (int r = 0; r < 8; r++) {
    digitalWrite(MAX7219_CS, LOW);
    for (int d = 3; d >= 0; d--) {
      shiftOut(MAX7219_DIN, MAX7219_CLK, MSBFIRST, r + 1);
      shiftOut(MAX7219_DIN, MAX7219_CLK, MSBFIRST, displayBuffer[d][r]);
    }
    digitalWrite(MAX7219_CS, HIGH);
  }
}

void clearBuffer() {
  memset(displayBuffer, 0, sizeof(displayBuffer));
}

void setup() {
  delay(500);
  randomSeed(analogRead(A0));

  pinMode(BTN_UP, INPUT_PULLUP);
  pinMode(BTN_DOWN, INPUT_PULLUP);
  pinMode(BTN_CONFIRM, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);

  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    oled.begin(SSD1306_SWITCHCAPVCC, 0x3D);
  }
  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);
  oled.display();

  initMatrixHardware();

  for (int d = 0; d < 4; d++) {
    for (int r = 0; r < 8; r++) displayBuffer[d][r] = 0xFF;
  }
  flushBufferToMatrix();
  tone(BUZZER_PIN, 1000, 150);
  delay(200);
  clearBuffer();
  flushBufferToMatrix();
}

void loop() {
  switch (currentState) {
    case STATE_MENU:     handleMenu();     break;
    case STATE_PLAYING:  handleGame();     break;
    case STATE_GAMEOVER: handleGameOver(); break;
  }
}

void handleMenu() {
  if (digitalRead(BTN_UP) == LOW) {
    selectedGame = (selectedGame > 0) ? selectedGame - 1 : TOTAL_GAMES - 1;
    tone(BUZZER_PIN, 900, 30);
    delay(180);
  }
  if (digitalRead(BTN_DOWN) == LOW) {
    selectedGame = (selectedGame < TOTAL_GAMES - 1) ? selectedGame + 1 : 0;
    tone(BUZZER_PIN, 900, 30);
    delay(180);
  }

  oled.clearDisplay();
  oled.setTextSize(2);
  oled.setCursor(10, 0);
  oled.print("OYUN SECIN");
  oled.drawFastHLine(0, 16, 128, SSD1306_WHITE);
  oled.setTextSize(1);
  oled.setCursor(0, 26);
  oled.print("-> ");
  oled.print(gameNames[selectedGame]);
  oled.setCursor(0, 44);
  oled.print("[Yukari/Asagi] Sec");
  oled.setCursor(0, 54);
  oled.print("[CONFIRM] Baslat");
  oled.display();

  static int animX = 0;
  static int dir = 1;
  clearBuffer();
  setPixelBuffer(animX, 3, true);
  setPixelBuffer(animX, 4, true);
  flushBufferToMatrix();
  animX += dir;
  if (animX >= 31 || animX <= 0) dir = -dir;
  delay(40);

  if (digitalRead(BTN_CONFIRM) == LOW) {
    delay(220);
    confirmReleased = false;
    initNewGame();
    currentState = STATE_PLAYING;
  }
}

void initNewGame() {
  score = 0;
  lastMoveTime = millis();
  clearBuffer();

  switch (selectedGame) {
    case 0:
      gameSpeed = 120;
      noteX = 31;
      noteY = random(1, 7);
      break;
    case 1:
      gameSpeed = 180;
      playerY = 3;
      for (int i = 0; i < 8; i++) obstacles[i] = -1;
      break;
    case 2:
      gameSpeed = 200;
      hunterY = 4;
      targetX = random(5, 28);
      targetY = random(0, 8);
      targetTimer = millis();
      break;
  }
  tone(BUZZER_PIN, 800, 80);
  delay(100);
  tone(BUZZER_PIN, 1200, 100);
}

void handleGame() {
  clearBuffer();

  if (digitalRead(BTN_CONFIRM) == HIGH) {
    confirmReleased = true;
  }

  // 1. Oyun: Muzik Ritmi
  if (selectedGame == 0) {
    for (int i = 0; i < 8; i++) {
      if (i % 2 == 0) setPixelBuffer(3, i, true);
    }

    if (millis() - lastMoveTime > (unsigned long)gameSpeed) {
      lastMoveTime = millis();
      noteX--;
      if (noteX < 0) {
        noteX = 31;
        noteY = random(1, 7);
        tone(BUZZER_PIN, 150, 60);
      }
    }

    if (digitalRead(BTN_CONFIRM) == LOW && confirmReleased) {
      confirmReleased = false;
      if (noteX >= 2 && noteX <= 4) {
        score++;
        noteX = 31;
        noteY = random(1, 7);
        tone(BUZZER_PIN, 1600, 30);
        if (gameSpeed > 50 && score % 3 == 0) gameSpeed -= 8;
      } else {
        tone(BUZZER_PIN, 300, 40);
      }
    }

    setPixelBuffer(noteX, noteY, true);
    setPixelBuffer(noteX + 1, noteY, true);
  }

  // 2. Oyun: Uzay Gemisi
  else if (selectedGame == 1) {
    if (digitalRead(BTN_UP) == LOW && playerY > 0) {
      playerY--;
      delay(70);
    }
    if (digitalRead(BTN_DOWN) == LOW && playerY < 7) {
      playerY++;
      delay(70);
    }

    if (millis() - lastMoveTime > (unsigned long)gameSpeed) {
      lastMoveTime = millis();
      for (int i = 0; i < 8; i++) {
        if (obstacles[i] != -1) {
          obstacles[i]--;
          if (obstacles[i] == 1 && i == playerY) {
            endGame();
            return;
          }
          if (obstacles[i] < 0) {
            obstacles[i] = -1;
            score++;
          }
        }
      }
      if (random(0, 100) < 35) {
        int r = random(0, 8);
        if (obstacles[r] == -1) obstacles[r] = 31;
      }
    }

    setPixelBuffer(1, playerY, true);
    setPixelBuffer(0, playerY, true);
    for (int i = 0; i < 8; i++) {
      if (obstacles[i] != -1) setPixelBuffer(obstacles[i], i, true);
    }
  }

  // 3. Oyun: Hedef Yakala
  else if (selectedGame == 2) {
    if (digitalRead(BTN_UP) == LOW && hunterY > 0) {
      hunterY--;
      delay(80);
    }
    if (digitalRead(BTN_DOWN) == LOW && hunterY < 7) {
      hunterY++;
      delay(80);
    }

    if (millis() - targetTimer > 3500) {
      endGame();
      return;
    }

    if (hunterY == targetY) {
      score++;
      targetX = random(4, 28);
      targetY = random(0, 8);
      targetTimer = millis();
      tone(BUZZER_PIN, 1400, 40);
    }

    if ((millis() / 150) % 2 == 0) {
      setPixelBuffer(targetX, targetY, true);
      setPixelBuffer(targetX + 1, targetY, true);
    }

    setPixelBuffer(1, hunterY, true);
    setPixelBuffer(2, hunterY, true);
  }

  flushBufferToMatrix();

  // OLED Ekran
  oled.clearDisplay();
  oled.setTextSize(1);
  oled.setCursor(0, 0);
  oled.print(gameNames[selectedGame]);
  oled.drawFastHLine(0, 11, 128, SSD1306_WHITE);
  oled.setTextSize(2);
  oled.setCursor(0, 20);
  oled.print("SKOR: ");
  oled.print(score);

  if (selectedGame == 2) {
    oled.setTextSize(1);
    oled.setCursor(0, 42);
    int timeLeft = 3500 - (int)(millis() - targetTimer);
    if (timeLeft < 0) timeLeft = 0;
    oled.print("ZAMAN: ");
    oled.print((float)timeLeft / 1000.0, 1);
    oled.print("s");
  }

  oled.setTextSize(1);
  oled.setCursor(0, 54);
  oled.print("EN YUKSEK: ");
  oled.print(highScore[selectedGame]);
  oled.display();
}

void endGame() {
  currentState = STATE_GAMEOVER;
  if (score > highScore[selectedGame]) highScore[selectedGame] = score;
  tone(BUZZER_PIN, 300, 200);
  delay(200);
  tone(BUZZER_PIN, 150, 300);
}

void handleGameOver() {
  oled.clearDisplay();
  oled.setTextSize(2);
  oled.setCursor(10, 5);
  oled.print("OYUN BITTI");
  oled.setTextSize(1);
  oled.setCursor(15, 32);
  oled.print("Toplam Skor: ");
  oled.print(score);
  oled.setCursor(15, 48);
  oled.print("[CONFIRM] - Menuye Don");
  oled.display();

  static boolean flash = false;
  for (int d = 0; d < 4; d++) {
    for (int r = 0; r < 8; r++) displayBuffer[d][r] = flash ? 0xFF : 0x00;
  }
  flushBufferToMatrix();
  flash = !flash;
  delay(200);

  if (digitalRead(BTN_CONFIRM) == LOW) {
    delay(220);
    currentState = STATE_MENU;
  }
}
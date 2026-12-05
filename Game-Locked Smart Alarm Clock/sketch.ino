#include <SPI.h>
#include <Wire.h>
#include <MD_MAX72xx.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <RTClib.h>

// ==================== HARDWARE & DRIVERS ====================
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES  4  
#define CS_PIN       5  
MD_MAX72XX mx = MD_MAX72XX(HARDWARE_TYPE, CS_PIN, MAX_DEVICES);

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 oled(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

RTC_DS3231 rtc;

// Joystick & Buzzer Pins
const int JOY_Y  = 35;  
const int JOY_X  = 34;  
const int JOY_SW = 13;  
const int BUZZER = 4;   

const int CLICK_TONE = 600; 

// ==================== SYSTEM STATES ====================
enum Mode { MODE_NORMAL, MODE_SET_ALARM_H, MODE_SET_ALARM_M, MODE_SET_GAME, MODE_ALARM_RINGING };
Mode currentMode = MODE_NORMAL;

int alarmHour = 7; int alarmMin = 0; 
int selectedGame = 1; 
bool alarmFiredThisMinute = false;   
bool isAlarmSet = false; 

bool lastSwState = HIGH;
unsigned long buzzerTimer = 0;
int musicStep = 0;
unsigned long menuActionTimer = 0; 

// ==================== UNIVERSAL GAME VARIABLES ====================
int skor = 0; const int kazanmaSkoru = 5;
unsigned long sonHareketZamani = 0; int oyunHizi = 130;

// Oyun 1 (Pong)
int paletY = 3; int topX = 4; int topY = 2; int topYonX = 1; int topYonY = 1; 

// 🐍 Oyun 2 (Yılan Oyunu )
struct Kordinat { int x; int y; };
Kordinat yilan[32]; 
int yilanBoyu = 3;
int yilanYonX = 1; int yilanYonY = 0; 
Kordinat yem;

// 🚀 Oyun 3 (Uzay Savaşı 
int gemiY = 3;         
int dusmanX = 31;      
int dusmanY = 3;       
int mermiX = -1;      
int mermiY = -1;        
unsigned long sonAtesZamani = 0;

// ==================== 🛠️ OLED PIXEL BITMAPS ====================
const unsigned char PROGMEM alarmIcon[] = {
  0x01, 0x80, 0x03, 0xc0, 0x07, 0xe0, 0x0f, 0xf0, 0x0f, 0xf0, 0x1f, 0xf8, 0x1f, 0xf8, 0x1f, 0xf8,
  0x1f, 0xf8, 0x3f, 0xfc, 0x7f, 0xfe, 0x7f, 0xfe, 0xff, 0xff, 0x03, 0xc0, 0x03, 0xc0, 0x01, 0x80
};

const unsigned char PROGMEM dereceIcon[] = {
  0x0e, 0x00, 0x11, 0x00, 0x11, 0x30, 0x11, 0x00, 0x11, 0x30, 0x11, 0x00, 0x11, 0x30, 0x11, 0x00,
  0x11, 0x00, 0x11, 0x00, 0x11, 0x00, 0x15, 0x00, 0x15, 0x00, 0x15, 0x00, 0x21, 0x00, 0x41, 0x00,
  0x45, 0x00, 0x45, 0x00, 0x45, 0x00, 0x2d, 0x00, 0x3f, 0x00, 0x1c, 0x00, 0x00, 0x00, 0x00, 0x00
};

// ==================== ALARM MUSIC ====================
const int melodiRitim[] = {100, 100, 200, 100, 100, 200, 80, 80, 80, 300};
const bool melodiSes[]  = {true, false, true, true, false, true, true, false, true, false};
const int melodiUzunluk = 10;

void playSound(int freq, int duration) {
  for (long i = 0; i < duration * 1000L; i += freq * 2) {
    digitalWrite(BUZZER, HIGH); delayMicroseconds(freq);
    digitalWrite(BUZZER, LOW);  delayMicroseconds(freq);
  }
}

void handleRitmikBuzzer() {
  if (millis() - buzzerTimer > melodiRitim[musicStep]) {
    buzzerTimer = millis();
    if (melodiSes[musicStep]) {
      for(int i=0; i<20; i++) {
        digitalWrite(BUZZER, HIGH); delayMicroseconds(800);
        digitalWrite(BUZZER, LOW);  delayMicroseconds(800);
      }
    } else {
      digitalWrite(BUZZER, LOW);
    }
    musicStep = (musicStep + 1) % melodiUzunluk;
  }
}

void yeniYemKoy() {
  yem.x = random(2, 30);
  yem.y = random(1, 7);
}

// ==================== SETUP ====================
void setup() {
  Serial.begin(115200);
  pinMode(JOY_SW, INPUT_PULLUP);
  pinMode(BUZZER, OUTPUT);

  mx.begin(); mx.control(MD_MAX72XX::INTENSITY, 2); mx.clear();

  if(!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { Serial.println("OLED Hatali"); }
  oled.clearDisplay(); oled.display();

  if (!rtc.begin()) { Serial.println("RTC Hatali"); }
  if (rtc.lostPower()) { rtc.adjust(DateTime(F(__DATE__), F(__TIME__))); }

  randomSeed(analogRead(39));
  playSound(CLICK_TONE, 150); 
}

// ==================== MAIN LOOP ====================
void loop() {
  int yVal = analogRead(JOY_Y);   
  int xVal = analogRead(JOY_X);   
  bool swState = digitalRead(JOY_SW); 

  if (currentMode == MODE_NORMAL) {
    DateTime now = rtc.now();
    if (isAlarmSet && now.hour() == alarmHour && now.minute() == alarmMin) {
      if (!alarmFiredThisMinute) {
        currentMode = MODE_ALARM_RINGING;
        skor = 0; musicStep = 0; mx.clear();
        
       
        topX = 4; topY = random(1, 7); topYonX = 1; topYonY = 1; oyunHizi = 130;
        
        
        yilanBoyu = 3; yilanYonX = 1; yilanYonY = 0; oyunHizi = 220;
        for(int i=0; i<yilanBoyu; i++) { yilan[i].x = 10 - i; yilan[i].y = 4; }
        yeniYemKoy();
        
       
        gemiY = 3; dusmanX = 31; dusmanY = random(1, 7); mermiX = -1;
        
        alarmFiredThisMinute = true;
      }
    } else {
      alarmFiredThisMinute = false; 
    }
  }

  if (currentMode == MODE_ALARM_RINGING) {
    alarmMultiGameLogic(xVal, yVal); 
  } else {
    menuAndClockLogic(xVal, yVal, swState); 
  }
}

// ==================== MENÜLER (TÜRKÇE UI) ====================
void menuAndClockLogic(int xVal, int yVal, bool swState) {
  DateTime now = rtc.now();
  oled.clearDisplay(); oled.setTextColor(SSD1306_WHITE);
  oled.drawRect(0, 0, 128, 64, SSD1306_WHITE);

  if (currentMode == MODE_NORMAL) {
    // ----------------- 上段 -----------------
    oled.setTextSize(2); oled.setCursor(35, 4);
    if(now.hour() < 10) oled.print('0'); oled.print(now.hour()); oled.print(':');
    if(now.minute() < 10) oled.print('0'); oled.print(now.minute());
    oled.drawFastHLine(0, 22, 128, SSD1306_WHITE);

    // ----------------- 中段 -----------------
    oled.drawBitmap(10, 25, alarmIcon, 16, 16, SSD1306_WHITE); 
    oled.setTextSize(1);
    if (!isAlarmSet) {
      oled.setCursor(35, 29); oled.print("Alarm Ayari Yok"); 
    } else {
      oled.setCursor(35, 25); oled.print("Alarm: ");
      if(alarmHour < 10) oled.print('0'); oled.print(alarmHour); oled.print(':');
      if(alarmMin < 10) oled.print('0'); oled.print(alarmMin);
      oled.setCursor(35, 34); oled.print("Secili Oyun: "); oled.print(selectedGame); 
    }
    oled.drawFastHLine(0, 44, 128, SSD1306_WHITE);

   
    oled.drawBitmap(12, 46, dereceIcon, 12, 24, SSD1306_WHITE);
    oled.setTextSize(1); oled.setCursor(35, 46); oled.print("Ic Sicaklik");
    oled.setCursor(35, 54); oled.print((int)rtc.getTemperature()); oled.print(" C");

    oled.setCursor(85, 54);
    if (isAlarmSet) {
      int curTargetMins = alarmHour * 60 + alarmMin;
      int curNowMins = now.hour() * 60 + now.minute();
      int diffMins = curTargetMins - curNowMins;
      if (diffMins <= 0) diffMins += 24 * 60; 
      oled.print("K:"); if(diffMins/60 < 10) oled.print('0'); oled.print(diffMins/60); oled.print("s");
    } else { oled.print("K:--s"); }

    mx.clear(); 
    if (swState == LOW && lastSwState == HIGH) {
      currentMode = MODE_SET_ALARM_H; playSound(CLICK_TONE, 50); delay(200);
    }
  } 
  else if (currentMode == MODE_SET_ALARM_H) {
    oled.drawFastHLine(0, 20, 128, SSD1306_WHITE);
    oled.setTextSize(1); oled.setCursor(6, 6);  oled.print("ALARM SAATI (YON TUSI)"); 
    oled.setTextSize(2); oled.setCursor(35, 32);
    if(alarmHour < 10) oled.print('0'); oled.print(alarmHour); oled.print(":--");
    
    if ((yVal < 500 || xVal > 3500) && millis() - menuActionTimer > 200) { 
      menuActionTimer = millis(); alarmHour = (alarmHour + 1) % 24; playSound(CLICK_TONE, 30); 
    }
    else if ((yVal > 3500 || xVal < 500) && millis() - menuActionTimer > 200) { 
      menuActionTimer = millis(); alarmHour = (alarmHour + 23) % 24; playSound(CLICK_TONE, 30); 
    }
    if (swState == LOW && lastSwState == HIGH) { 
      currentMode = MODE_SET_ALARM_M; playSound(CLICK_TONE, 50); delay(200);
    }
  } 
  else if (currentMode == MODE_SET_ALARM_M) {
    oled.drawFastHLine(0, 20, 128, SSD1306_WHITE);
    oled.setTextSize(1); oled.setCursor(6, 6);  oled.print("ALARM DAKIKA (YON TUSI)"); 
    oled.setTextSize(2); oled.setCursor(35, 32);
    oled.print("--:"); if(alarmMin < 10) oled.print('0'); oled.print(alarmMin);
    
    if ((yVal < 500 || xVal > 3500) && millis() - menuActionTimer > 180) { 
      menuActionTimer = millis(); alarmMin = (alarmMin + 1) % 60; playSound(CLICK_TONE, 30); 
    }
    else if ((yVal > 3500 || xVal < 500) && millis() - menuActionTimer > 180) { 
      menuActionTimer = millis(); alarmMin = (alarmMin + 59) % 60; playSound(CLICK_TONE, 30); 
    }
    if (swState == LOW && lastSwState == HIGH) { 
      currentMode = MODE_SET_GAME; playSound(CLICK_TONE, 50); delay(200);
    }
  }
  else if (currentMode == MODE_SET_GAME) {
    oled.drawFastHLine(0, 20, 128, SSD1306_WHITE);
    oled.setTextSize(1); oled.setCursor(10, 6);  oled.print("OYUN SECIN (YON TUSI)"); 
    oled.setTextSize(1); oled.setCursor(20, 35);
    if (selectedGame == 1)      oled.print("> 1. PONG DEK");
    else if (selectedGame == 2) oled.print("> 2. YILAN (SNAKE)");
    else if (selectedGame == 3) oled.print("> 3. UZAY SAVASI");

    if ((yVal < 500 || xVal > 3500) && millis() - menuActionTimer > 250) {
      menuActionTimer = millis(); selectedGame = (selectedGame % 3) + 1; playSound(CLICK_TONE, 40);
    }
    else if ((yVal > 3500 || xVal < 500) && millis() - menuActionTimer > 250) {
      menuActionTimer = millis(); selectedGame = (selectedGame == 1) ? 3 : selectedGame - 1; playSound(CLICK_TONE, 40);
    }
    if (swState == LOW && lastSwState == HIGH) {
      isAlarmSet = true; currentMode = MODE_NORMAL; playSound(CLICK_TONE + 400, 300); delay(200);
    }
  }
  lastSwState = swState; oled.display();
}

// ==================== OYUN LOGIC ====================
void alarmMultiGameLogic(int xVal, int yVal) {
  unsigned long simdikiZaman = millis();
  handleRitmikBuzzer(); 

  oled.clearDisplay();
  oled.drawRect(0, 0, 128, 64, SSD1306_WHITE); 

  oled.setTextSize(1); oled.setCursor(20, 6);   oled.print("UYANMA VAKTI !"); 
  oled.drawFastHLine(0, 22, 128, SSD1306_WHITE); 

  oled.setTextSize(2); oled.setCursor(20, 26);  oled.print("PUAN: "); oled.print(skor); oled.print("/5");
  oled.drawFastHLine(0, 44, 128, SSD1306_WHITE); 
  
  oled.setTextSize(1); oled.setCursor(8, 50);  
  if(selectedGame == 1)      oled.print("Topu raketle yakala");
  else if(selectedGame == 2) oled.print("Yemi ye, buyu!");
  else if(selectedGame == 3) oled.print("Dusman gemilerini vur");
  oled.display();

  // ------------------ OYUN 1: PONG ------------------
  if (selectedGame == 1) {
    if (yVal < 1000 && simdikiZaman - menuActionTimer > 60) {
      menuActionTimer = simdikiZaman; if (paletY > 1) { mx.setPoint(paletY+1, 31, false); paletY--; }
    }
    else if (yVal > 3000 && simdikiZaman - menuActionTimer > 60) {
      menuActionTimer = simdikiZaman; if (paletY < 6) { mx.setPoint(paletY-1, 31, false); paletY++; }
    }
    mx.setPoint(paletY-1, 31, true); mx.setPoint(paletY, 31, true); mx.setPoint(paletY+1, 31, true);

    if (simdikiZaman - sonHareketZamani > oyunHizi) {
      sonHareketZamani = simdikiZaman;
      mx.setPoint(topY, topX, false); topX += topYonX; topY += topYonY;
      if (topY <= 0) { topY = 0; topYonY = 1; } else if (topY >= 7) { topY = 7; topYonY = -1; }
      if (topX <= 0) { topX = 0; topYonX = 1; }
      if (topX >= 31) {
        if (topY >= paletY - 1 && topY <= paletY + 1) { topX = 30; topYonX = -1; skor++; if(oyunHizi > 60) oyunHizi -= 12; } 
        else { skor = 0; oyunHizi = 130; topX = 4; topY = random(1, 7); topYonX = 1; topYonY = 1; mx.clear(); }
      }
      mx.setPoint(topY, topX, true);
    }
  }

  // ------------------ 🐍 OYUN 2: YILAN ------------------
  else if (selectedGame == 2) {
    if (simdikiZaman - menuActionTimer > 250) { 
      if (xVal < 1000) { 
        menuActionTimer = simdikiZaman;
        int eskiYonX = yilanYonX;
        yilanYonX = yilanYonY;      
        yilanYonY = -eskiYonX;
      }
      else if (xVal > 3000) { 
        menuActionTimer = simdikiZaman;
        int eskiYonX = yilanYonX;
        yilanYonX = -yilanYonY;     
        yilanYonY = eskiYonX;
      }
    }

    if (simdikiZaman - sonHareketZamani > oyunHizi) {
      sonHareketZamani = simdikiZaman;
      mx.clear();

      Kordinat yeniKafa = { yilan[0].x + yilanYonX, yilan[0].y + yilanYonY };

      if (yeniKafa.x < 0 || yeniKafa.x > 31 || yeniKafa.y < 0 || yeniKafa.y > 7) {
        skor = 0; yilanBoyu = 3; yilanYonX = 1; yilanYonY = 0;
        for(int i=0; i<yilanBoyu; i++) { yilan[i].x = 10 - i; yilan[i].y = 4; }
        yeniYemKoy(); return;
      }

      for (int i = 1; i < yilanBoyu; i++) {
        if (yeniKafa.x == yilan[i].x && yeniKafa.y == yilan[i].y) {
          skor = 0; yilanBoyu = 3; yilanYonX = 1; yilanYonY = 0;
          for(int j=0; j<yilanBoyu; j++) { yilan[j].x = 10 - j; yilan[j].y = 4; }
          yeniYemKoy(); return;
        }
      }

      if (yeniKafa.x == yem.x && yeniKafa.y == yem.y) {
        skor++;
        if (yilanBoyu < 32) yilanBoyu++;
        yeniYemKoy();
      }

      for (int i = yilanBoyu - 1; i > 0; i--) { yilan[i] = yilan[i - 1]; }
      yilan[0] = yeniKafa;

      for (int i = 0; i < yilanBoyu; i++) { mx.setPoint(yilan[i].y, yilan[i].x, true); }
      mx.setPoint(yem.y, yem.x, true);
    }
  }

  // ------------------ 🚀 OYUN 3: UZAY SAVASI ------------------
  else if (selectedGame == 3) {
    
    if (yVal < 1000 && simdikiZaman - menuActionTimer > 60) {
      menuActionTimer = simdikiZaman; if (gemiY > 1) gemiY--;
    }
    else if (yVal > 3000 && simdikiZaman - menuActionTimer > 60) {
      menuActionTimer = simdikiZaman; if (gemiY < 6) gemiY++;
    }

    
    if (mermiX == -1 && simdikiZaman - sonAtesZamani > 400) {
      sonAtesZamani = simdikiZaman;
      mermiX = 2;
      mermiY = gemiY;
    }

    
    if (simdikiZaman - sonHareketZamani > 60) { 
      sonHareketZamani = simdikiZaman;
      mx.clear();

      // 1.
      mx.setPoint(gemiY, 0, true);
      mx.setPoint(gemiY, 1, true);
      mx.setPoint(gemiY - 1, 0, true);
      mx.setPoint(gemiY + 1, 0, true);

      // 2. 
      if (mermiX != -1) {
        mermiX += 2; 
        if (mermiX > 31) {
          mermiX = -1; 
        } else {
          mx.setPoint(mermiY, mermiX, true);
        }
      }

      // 3.
      static int dusmanHizSayaci = 0;
      dusmanHizSayaci++;
      if (dusmanHizSayaci >= 2) {
        dusmanHizSayaci = 0;
        dusmanX--;
        if (dusmanX < 0) { 
          skor = 0;
          dusmanX = 31;
          dusmanY = random(1, 7);
        }
      }
     
      mx.setPoint(dusmanY, dusmanX, true);
      if (dusmanX > 0) mx.setPoint(dusmanY, dusmanX - 1, true);

      // 4. 
      if (mermiX != -1 && (mermiY == dusmanY) && (mermiX >= dusmanX - 1 && mermiX <= dusmanX + 1)) {
        skor++;
        mermiX = -1; 
        dusmanX = 31; 
        dusmanY = random(1, 7);
        playSound(900, 40);
      }
    }
  }

  if (skor >= kazanmaSkoru) {
    digitalWrite(BUZZER, LOW); 
    playSound(1200, 500); 
    mx.clear(); oled.clearDisplay();
    currentMode = MODE_NORMAL; 
  }
}
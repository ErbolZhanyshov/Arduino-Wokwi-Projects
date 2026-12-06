# 🎮 Microcontroller Mini Game Console

<p align="center">
  <img src="images/image.png" width="700">
</p>

<p align="center">
  <img src="images/imagecopy.png" width="32%">
  <img src="images/imagecopy2.png" width="32%">
</p>

A multi-game mini console developed for a **Microcontroller course** using Arduino Uno, a 32x8 MAX7219 LED Matrix, a 128x64 SSD1306 OLED Display, three push buttons, and a buzzer.

Built and tested in **Wokwi**, featuring three interactive mini-games.

## ✨ Features

- OLED menu, live scores, and high-score tracking.
- 32x8 LED Matrix graphics.
- Buzzer sound effects.
- Dynamic difficulty and countdown timer.
- Three different mini-games.

## 🕹️ Mini Games

1. **🎵 Music Rhythm:** Press Confirm when the moving note reaches the target zone.
2. **🚀 Spaceship:** Dodge incoming obstacles using Up and Down buttons.
3. **🎯 Catch the Target:** Align with the target before the 3.5-second timer expires.

## 🔧 Hardware & Libraries

| Component | Arduino Pin |
|---|---|
| MAX7219 (DIN, CS, CLK) | 11, 10, 13 |
| OLED (SDA, SCL) | A4, A5 |
| Buzzer | 9 |
| Buttons (Up, Down, Confirm) | 2, 3, 4 |

**Libraries:** `SPI.h`, `Wire.h`, `Adafruit_GFX.h`, `Adafruit_SSD1306.h`

## 🚀 Simulation

1. Open the project in Wokwi.
2. Run the simulation.
3. Navigate using Up / Down.
4. Press Confirm to start a game.

[**▶ Open Wokwi Simulation**](https://wokwi.com/projects/466617840615829505)

---

*Developed as part of a Microcontroller course project.*
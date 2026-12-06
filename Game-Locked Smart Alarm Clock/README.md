# ⏰ Game-Locked Smart Alarm Clock

<p align="center">
  <img src="images/alarm_photo.png" width="700">
</p>

<p align="center">
  <img src="images/alarm_photo2.png" width="32%">
  <img src="images/alarm_photo3.png" width="32%">
  <img src="images/alarm_photo4.png" width="32%">
</p>

An ESP32-based smart alarm clock developed in **Wokwi**. To turn off the alarm, users must complete a mini-game and reach **5 points**.

## ✨ Features

- Real-time clock and alarm status.
- Alarm setup using an analog joystick.
- Ambient temperature monitoring with DS3231.
- OLED display and LED Matrix interface.
- Buzzer alerts and interactive wake-up games.
- Game-based alarm dismissal system.

## 🕹️ Mini Games

1. **🏓 Pong:** Move the paddle to bounce the ball and score 5 points.
2. **🐍 Snake:** Eat food while avoiding walls and your own tail.
3. **🚀 Space Shooter:** Dodge and shoot incoming enemy ships.

## 🔧 Hardware & Pin Configuration

| Component | ESP32 Pin |
|---|---|
| MAX7219 Matrix (CS) | `5` |
| OLED & DS3231 (SDA) | `21` |
| OLED & DS3231 (SCL) | `22` |
| Joystick (VRX) | `34` |
| Joystick (VRY) | `35` |
| Joystick (SW) | `13` |
| Buzzer | `4` |

## 🚀 Simulation

Open the project in Wokwi and start the simulation.

**[▶️ Open Wokwi Project](https://wokwi.com/projects/466445629122259969)**

---

*Developed as part of a Microcontroller course project.*
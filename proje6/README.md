# ⏱️ Timer Interrupt – 12-Hour Up Counter (Wokwi)

An **Arduino Uno simulation project** developed for **Föy 10 (Timer Interrupt Application)** using the `TimerOne.h` library.

The project implements a 12-hour up-counter that increments every second and displays the time (`HH:MM:SS`) on the Serial Monitor. When the button is pressed, a 3-second reset delay begins, indicated by the red LED. Afterward, the counter resets to `00:00:00` and resumes counting with the green LED.

## 🔌 Hardware & Wiring

- **Push Button:** Digital pin 8 with a 10kΩ pull-down resistor.
- **Green LED:** Pin 6 (Counting).
- **Red LED:** Pin 7 (3-second reset delay).
- **LED Resistors:** 220Ω each.
- **Serial Monitor:** 9600 baud.

## 🚀 How to Run in Wokwi

1. Create an Arduino Uno project in Wokwi.
2. Add the `TimerOne` library.
3. Upload the code and configure `diagram.json`.
4. Start the simulation and open the Serial Monitor.

## 📸 Simulation Screenshot

<p align="center">
  <img src="images/image.png" width="700" alt="Wokwi Simulation">
</p>

- **Wokwi Simulation:** [Run Simulation](https://wokwi.com/projects/483120887034138625)
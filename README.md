# 🚦 STM32 Traffic Light Controller (2-Way System)

## 📌 Overview
This project implements a **2-way traffic light control system** using the **STM32F103RB microcontroller**.  
It simulates a real-world traffic light with multiple operating modes, user interaction, and real-time display.

The system demonstrates key embedded concepts such as:
- Timer-based control
- State machine design
- User input handling
- I2C communication

---

## ⚙️ Features

### 🔁 Automatic Mode
- Operates like a standard traffic light system
- Two directions alternate using:
  - Red
  - Yellow
  - Green
- Runs continuously without user interaction

---

### 🎮 Manual Mode
- User can manually control the traffic lights
- A push button is used to:
  - Change light states
  - Override automatic behavior

---

### ⚙️ Tuning Mode
- Allows adjustment of timing parameters:
  - Green duration
  - Yellow duration
  - Red duration
- Updated values can be saved and reused
- Helps simulate different traffic conditions

---

### 📺 LCD Display (I2C)
- Displays real-time system information:
  - Countdown timer
  - Current mode (Auto / Manual / Tuning)
  - Light status
- Uses I2C communication for simplicity

---

## 🧩 Hardware Components
- STM32F103RB (Microcontroller)
- LEDs (Red, Yellow, Green for each direction)
- Push Buttons (mode control)
- LCD I2C module
- Internal timers


## 🔄 System Workflow

1. System starts in **Automatic Mode**
2. User presses button to switch modes:
   - Auto → Manual → Tuning → Auto
3. Behavior in each mode:
   - **Auto:** Runs normally
   - **Manual:** Button changes lights
   - **Tuning:** Adjust timing values
4. LCD continuously updates system status

---

## 🛠️ Technologies Used
- Embedded C
- STM32 HAL Library
- I2C Communication
- Timer Interrupts
- Schedule O(1)




## 📄 License
This project is for educational purposes.

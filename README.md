# 💊 Arduino Smart Pillbox

An IoT-enabled smart pillbox and alarm system designed to help patients take their medications on schedule. It monitors whether the pillbox lid is opened within a configurable time window around the set alarm time and alerts the patient if they miss their dose.

Live Simulation: [Wokwi Interactive Circuit Simulation](https://wokwi.com/projects/464616924351290369)

---

## 📋 Problem Statement

Patients on medication often forget to take their drugs on time. Missed or delayed doses can reduce the effectiveness of treatments and, in some cases, pose serious health risks.

## 💡 Proposed Solution

Our smart pillbox monitors if the patient has opened the pillbox within a certain window around their set reminder time. If they have not, an audible alarm sounds until they either open the box or the alarm window elapses.

---

## 🔧 Hardware Components

- **Control Unit:** Arduino (e.g., Uno)
- **Time Tracking:** DS3231 Real-Time Clock (RTC) Module
- **Sensors:** Reed Switch (to detect when the lid is open)
- **Inputs:** 2x Push Buttons (for adjusting Hour and Minute settings)
- **Output Alerts:** Active/Passive Buzzer, 16x2 LCD Display (utilizing a potentiometer and resistor for contrast)
- **Prototyping:** Half Breadboard and connecting wires

### Pin Mapping

| Component | Arduino Pin | Description |
|---|---|---|
| **Buzzer** | Pin 8 | Sound output for alarm alerts |
| **Reed Switch** | Pin 9 | Lid sensor configured with `INPUT_PULLUP` (Lid open = `LOW` / closed = `HIGH`) |
| **Hour Button** | Pin 10 | Increment alarm hour |
| **Minute Button** | Pin 13 | Increment alarm minute (5-minute steps) |
| **LCD RS** | Pin 12 | LiquidCrystal control pin |
| **LCD Enable** | Pin 11 | LiquidCrystal control pin |
| **LCD D4** | Pin 5 | LiquidCrystal data pin |
| **LCD D5** | Pin 4 | LiquidCrystal data pin |
| **LCD D6** | Pin 3 | LiquidCrystal data pin |
| **LCD D7** | Pin 2 | LiquidCrystal data pin |
| **DS3231 RTC** | I2C (SDA/SCL) | Time tracking module |

---

## 🔄 User Flow & System Logic

### 1. Setting the Alarm Time
- Pressing the **Hour Button** increments the alarm hour (+1 hour per press, wrapping back after 12 AM).
- Pressing the **Minute Button** increments the alarm minute (+5 minutes per press, wrapping back after 60 minutes).
- While setting the alarm, the LCD switches to show **"Alarm Time"**.
- After 5 seconds of button inactivity (`SETTINGS_TIMEOUT`), the display resumes its normal alternating mode.

### 2. Normal Operation
- The LCD display alternates every 3 seconds (`DISPLAY_TIME`) between the **Current Time** and the **Alarm Time**.
- **Pre-alarm window:** If the patient opens the pillbox within 30 minutes (`MARGIN`) before the set alarm time, the alarm is marked as satisfied for that cycle and will not sound.

### 3. Alarm Triggered
- If the set alarm time arrives and the patient has not opened the pillbox during the pre-alarm window, the buzzer starts beeping (300 ms on / 500 ms off).
- The alarm continues to beep until either:
  1. The patient opens the pillbox.
  2. The post-alarm window elapses (30 minutes after the set time).

### 4. Snooze
- Pressing either button while the alarm is beeping will snooze the buzzer.
- Once the patient eventually opens the pillbox, the snooze state is cleared, and the regular alarm schedule is restored.

---

## 📁 Code Organization

The source code is modularized into the following files:

- **[SSG_336_Mini_Project.ino](SSG_336_Mini_Project.ino):** Main sketch containing setup and loop procedures.
- **[Alarm.h](Alarm.h):** Core state machine that evaluates alarm triggers, tracks window states, handles snooze, and controls buzzer beeps.
- **[Button.h](Button.h):** Wrapper for debouncing and handling button clicks on release events.
- **[Display.h](Display.h):** Logic for initializing and updating the 16x2 LCD display.
- **[Settings.h](Settings.h):** Stores the alarm settings (hour and minute) and handles value incrementation.
- **[Time.h](Time.h):** Interface to interact with the DS3231 RTC module (normalizes 12-hour AM/PM formatting to 24-hour style).

---

## ⚠️ Current Limitations

1. The set alarm time is stored in volatile memory and is lost upon power loss.
2. The system only supports a single daily alarm time.

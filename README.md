# ♻️ Smart Waste Segregation System

An Arduino-based **automated waste sorting system** that detects and classifies waste into:
- Wet waste
- Dry waste
- Bottle/plastic waste

It uses a combination of **IR sensors, water sensor, servos, LCD display, and control logic** to simulate a smart bin system.

---

## 📌 Features

- 🚪 Automatic bin activation system (door servo control)
- 📡 IR-based waste detection
- 💧 Water sensor for wet waste classification
- 🧴 Bottle detection via IR sensor
- 🔄 Servo-driven waste sorting mechanism
- 🖥️ LCD I2C status display
- 🚨 System safety state (no waste detection check)
- 🔁 Auto-reset after every sorting cycle

---

## 🧠 How It Works

### 1. System Activation
- User presses button
- Door opens via servo
- IR sensor checks for waste presence
- If no waste detected → system resets

---

### 2. Waste Detection Logic

The system classifies waste in this order:

#### 💧 Wet Waste
- Detected via water sensor (`analog > threshold`)
- Sorted to wet compartment
- Temporary servo cycles for disposal

#### 🧴 Bottle Waste
- Detected via IR sensor
- Sorted to bottle compartment

#### 🗑️ Dry Waste
- Default category if not wet or bottle

---

## 🔄 Sorting Flow

| Waste Type | Detection Method | Servo Action |
|------------|-----------------|--------------|
| Wet Waste  | Water sensor    | Left bin (40°) + disposal cycle |
| Bottle     | IR sensor LOW   | Middle bin (80°) |
| Dry Waste   | Default case    | Right bin (150°) |

---

## 🔌 Hardware Requirements

- Arduino Uno / Nano
- Water sensor module
- IR sensors (x2)
- 3x Servo motors
- 16x2 I2C LCD display
- Push button
- LED indicator (optional)

---

## 🔗 Pin Configuration

| Component | Pin |
|----------|-----|
| Water Sensor | A0 |
| Button | D8 |
| IR Sensor (Bottle) | D3 |
| IR Sensor (Active) | D2 |
| Temporary Servo | D5 |
| Segregation Servo | D6 |
| Door Servo | D7 |
| Red LED | D10 |

---

## 📦 Libraries Used

Install via Arduino Library Manager:

- `Wire.h` (built-in)
- `LiquidCrystal_I2C`
- `Servo`

---

## ⚙️ Setup Instructions

1. Clone this repository
2. Open `.ino` file in Arduino IDE
3. Install required libraries
4. Wire components according to pin map
5. Upload to Arduino
6. Power system and press button to start cycle

---

## 🧩 System Behavior

- Starts in **idle state (bin open)**
- Activates only when button is pressed and waste is detected
- Uses sensors to classify waste type
- Moves servo motors to corresponding bin
- Displays status on LCD
- Automatically resets after each cycle

---

## ⚠️ Important Notes

- System relies heavily on sensor calibration
- Water threshold (`WET_THRESHOLD`) may need tuning
- Uses blocking `delay()` calls (not real-time optimized)
- Servo angles may require mechanical adjustment

---

## 🚀 Possible Improvements

- Replace delay logic with state machine (non-blocking)
- Add weight sensor (HX711 integration not used yet)
- Add IoT monitoring (ESP32 upgrade)
- Improve classification accuracy using multiple sensor fusion
- Add LCD progress animations

---

## 🧑‍💻 Author

This prototype is made for SHS students for their their thesis.

---

## ⚠️ Disclaimer

This is a prototype system. Do not use it for real-world waste management unless you enjoy chaotic misclassification of trash.

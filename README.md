# Electronic Circuits Lab & Hardware Project: Mini Calculator

This repository contains the complete code for all laboratory experiments along with the source code and hardware setup guide for the end-term internal assessment project: **Arduino-Based Mini Calculator**.

---

## Repository Contents
* `/Experiments` — Lab experiment programs and verification files.
* `/Hardware_Project_Mini_Calculator` — Complete source code and wiring details for the hardware Mini Calculator.

---

## Hardware Project: Mini Calculator

### 1. Components Required
| Component | Quantity | Description |
| :--- | :---: | :--- |
| **Arduino Uno** (or Nano) | 1 | Microcontroller board |
| **4x4 Matrix Keypad** | 1 | Membrane or tactile push-button keypad |
| **16x2 LCD with I2C Module** | 1 | Displays input expressions and results |
| **Jumper Wires** | ~12 | Male-to-Male / Male-to-Female |
| **USB Cable / 9V Battery** | 1 | Power supply for Arduino |

---

### 2. Circuit Wiring & Pin Connections

#### **A. 16x2 I2C LCD to Arduino**
| LCD I2C Pin | Arduino Pin |
| :--- | :--- |
| **GND** | `GND` |
| **VCC** | `5V` |
| **SDA** | `A4` |
| **SCL** | `A5` |

#### **B. 4x4 Matrix Keypad to Arduino**
*(From left to right facing the front of the keypad: Pins 1–4 are Rows, Pins 5–8 are Columns)*
| Keypad Pin | Function | Arduino Pin |
| :--- | :--- | :--- |
| Pin 1 | Row 1 (`1 2 3 +`) | `D9` |
| Pin 2 | Row 2 (`4 5 6 -`) | `D8` |
| Pin 3 | Row 3 (`7 8 9 *`) | `D7` |
| Pin 4 | Row 4 (`C 0 = /`) | `D6` |
| Pin 5 | Col 1 (`1 4 7 C`) | `D5` |
| Pin 6 | Col 2 (`2 5 8 0`) | `D4` |
| Pin 7 | Col 3 (`3 6 9 =`) | `D3` |
| Pin 8 | Col 4 (`+ - * /`) | `D2` |

---

### 3. Software Setup & Installation

1. **Install Arduino IDE:** Download and install the [Arduino IDE](https://www.arduino.cc/en/software).
2. **Install Required Libraries:**
   Open the Arduino IDE, go to **Sketch → Include Library → Manage Libraries...**, and install:
   * **`LiquidCrystal I2C`** by Frank de Brabander
   * **`Keypad`** by Mark Stanley, Alexander Brevig
3. **Upload Code:**
   * Open `Hardware_Project_Mini_Calculator/mini_calculator.ino`.
   * Select **Board:** `Arduino Uno` and the active **Port** under the **Tools** menu.
   * Click **Upload**.

---

### 4. Troubleshooting Tips for Demo
* **LCD turns on but shows no text:** Adjust the blue potentiometer screw on the back of the I2C module using a small screwdriver until the characters appear clearly.
* **LCD stays blank:** Change `LiquidCrystal_I2C lcd(0x27, 16, 2);` to `0x3F` in line 6 of the code, as some I2C modules use `0x3F` as their default address.
* **Wrong keys appearing:** Reverse the order of `rowPins` or `colPins` depending on your keypad's pinout orientation.

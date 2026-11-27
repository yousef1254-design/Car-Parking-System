# Car Parking Sensor System (ATmega32)

An embedded systems project implementing a **Car Parking Sensor** on an **ATmega32** microcontroller running at **16 MHz** using a **Layered Architecture** (MCAL, HAL, and Application layers). The system measures obstacle distance using an ultrasonic sensor and provides real-time distance feedback on a 16x2 LCD along with visual (LEDs) and audible (Buzzer) proximity alerts[cite: 11, 12].

## System Architecture

The firmware follows a layered model architecture:
- **Application Layer:** Main parking control logic, distance threshold evaluation, LCD display updates, and alert handling[cite: 11].
- **HAL (Hardware Abstraction Layer):** `Ultrasonic`, `LCD`, `LED`, `Buzzer`[cite: 11].
- **MCAL (Microcontroller Abstraction Layer):** `GPIO`, `ICU` (Input Capture Unit)[cite: 11].

## Features & Distance Mapping

- **Ultrasonic Distance Measurement:** Measures the distance to nearby obstacles in centimeters using echo pulse timing[cite: 11, 12].
- **16x2 LCD Display (4-bit Mode):** Displays the measured distance in centimeters and shows `"Stop"` when the obstacle is very close[cite: 11, 12, 13].
- **Proximity LEDs & Buzzer Mapping:**
  - **Distance ≤ 5 cm:** Red, Green, and Blue LEDs flashing, Buzzer ON, LCD shows `"Stop"`[cite: 11].
  - **6 cm ≤ Distance ≤ 10 cm:** Red, Green, and Blue LEDs ON, Buzzer OFF[cite: 11].
  - **11 cm ≤ Distance ≤ 15 cm:** Red and Green LEDs ON, Blue LED OFF[cite: 11].
  - **16 cm ≤ Distance ≤ 20 cm:** Red LED ON, Green and Blue LEDs OFF[cite: 11].
  - **Distance > 20 cm:** All LEDs OFF, Buzzer OFF[cite: 11].

## Hardware & Pin Connections

| Component | Pin / Port Connection | Notes |
| :--- | :--- | :--- |
| **Microcontroller** | ATmega32 | System Clock: `16 MHz`[cite: 11, 12] |
| **Ultrasonic Echo** | `PD6` | Echo input pin[cite: 13, 14] |
| **Ultrasonic Trigger** | `PD7` | Trigger output pin[cite: 13, 14] |
| **16x2 LCD (4-bit)** | `RS`: `PA1`, `E`: `PA2`, `RW`: `GND`, `D4–D7`: `PA3–PA6` | 4-bit data mode, write-only (`RW` to GND)[cite: 13, 14] |
| **Red LED** | `PC0` | Proximity indicator[cite: 13, 14] |
| **Green LED** | `PC1` | Proximity indicator[cite: 13, 14] |
| **Blue LED** | `PC2` | Proximity indicator[cite: 13, 14] |
| **Buzzer** | `PC5` | Driven via transistor stage (`<= 5 cm` alert)[cite: 12, 13, 14] |

## Simulation & Tools
- **IDE / Compiler:** Eclipse IDE with AVR toolchain (`ATmega32`, `16 MHz`)[cite: 11]
- **Simulation:** Proteus[cite: 14]

![Proteus Simulation Circuit](docs/proteus_circuit.png)

## How to Build & Run
1. Import the project into **Eclipse IDE** using `.project` and `.cproject`.
2. Confirm the target MCU is **ATmega32** and frequency is **16 MHz**[cite: 11].
3. Build the project to generate the output firmware.
4. Load the firmware into the **ATmega32** in **Proteus** and run the simulation[cite: 14].

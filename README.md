<div align="center">
    <h1>KeyLock</h1>
    <p>A password-based access control system built with Arduino, featuring an OLED display, a 4x4 matrix keypad, LED indicators, and non-blocking audio feedback.</p>
    <p>
        <img src="https://img.shields.io/badge/status-in%20development-orange?style=flat-square" alt="Status: in development"/>
        <img src="https://img.shields.io/badge/purpose-educational%20%2F%20hobby-8957e5?style=flat-square" alt="Purpose: educational / hobby"/>
        <img src="https://img.shields.io/badge/platform-Arduino%20Uno-00979D?style=flat-square&logo=arduino&logoColor=white" alt="Platform: Arduino Uno"/>
        <img src="https://img.shields.io/badge/language-C%2B%2B-00599C?style=flat-square&logo=cplusplus&logoColor=white" alt="Language: C++"/>
        <img src="https://img.shields.io/badge/interface-OLED%20%2B%20Keypad-6e7781?style=flat-square" alt="Interface: OLED and keypad"/>
    </p>
</div>

---

## About This Project

> [!IMPORTANT]  
> **Educational / hobby project.** KeyLock is a personal project born from my curiosity about **electronics and embedded systems**. It was built purely for learning and experimentation, and it **does not reflect my professional field of work**.
>
> The code and hardware design favor **clarity and exploration** over production-grade security or robustness.

---

## Table of Contents

- [About This Project](#about-this-project)
- [Overview](#overview)
- [Showcase](#showcase)
- [Features](#features)
- [Hardware](#hardware)
    - [Components](#components)
    - [Pin Configuration](#pin-configuration)
- [Getting Started](#getting-started)
    - [Dependencies](#dependencies)
    - [Installation](#installation)
- [Usage](#usage)
    - [Keypad Controls](#keypad-controls)
    - [Password Configuration](#password-configuration)
    - [Authentication Results](#authentication-results)
- [System Architecture](#system-architecture)
    - [Application States](#application-states)
    - [Buzzer States](#buzzer-states)
    - [Non-blocking Timing](#non-blocking-timing)
- [Project Structure](#project-structure)
- [Roadmap](#roadmap)
- [Author](#author)
- [License](#license)

---

## Overview

**KeyLock** is an **embedded access control system** built on an **Arduino Uno**. It validates numeric passwords entered through a **4x4 matrix keypad** and gives visual and audio feedback through an **OLED display**, **two LEDs**, and a **buzzer**.

The system uses a **state-based architecture** to manage authentication, access results, and hardware feedback. Time-dependent operations rely on `millis()`, so the program runs **without blocking delays**.

The project was developed to explore **embedded systems**, **hardware interfacing**, **state management**, and **modular programming in C++**.

---

## Showcase

<p align="center">
    <img src="./assets/hardware-setup.png" alt="KeyLock hardware setup" width="700"><br>
    <em>KeyLock physical hardware setup</em>
</p>

---

## Features

- **Password Authentication:** Validates an 8-digit numeric password.
- **OLED Interface:** Displays the current input and the authentication result.
- **Matrix Keypad:** Supports numeric input and dedicated control keys.
- **LED Indicators:** Gives visual feedback for authentication results.
- **Audio Feedback:** Plays two short beeps when authentication fails.
- **Non-blocking Execution:** Uses `millis()` to manage timing instead of `delay()`.
- **State-based Architecture:** Separates the input, success, and error states.
- **Input Management:** Supports deleting the last digit and clearing the entire input.

---

## Hardware

### Components

| Component                                 | Quantity    |
|:------------------------------------------|:-----------:|
| Arduino Uno                               | 1           |
| 4x4 Matrix Keypad                         | 1           |
| 0.96" OLED Display (SSD1306, 128x64, I2C) | 1           |
| Green LED                                 | 1           |
| Red LED                                   | 1           |
| 220 Ω Resistor                            | 2           |
| Buzzer                                    | 1           |
| Breadboard                                | 1           |
| Jumper Wires                              | As required |

### Pin Configuration

| Component       | Arduino Pin |
|:----------------|:------------|
| Keypad Row 1    | `D2`        |
| Keypad Row 2    | `D3`        |
| Keypad Row 3    | `D4`        |
| Keypad Row 4    | `D5`        |
| Keypad Column 1 | `D6`        |
| Keypad Column 2 | `D7`        |
| Keypad Column 3 | `D8`        |
| Keypad Column 4 | `D9`        |
| Buzzer          | `D10`       |
| Red LED         | `D11`       |
| Green LED       | `D12`       |
| OLED SDA        | `A4`        |
| OLED SCL        | `A5`        |

---

## Getting Started

### Dependencies

The project uses the following Arduino libraries:

- **Adafruit GFX Library:** Graphics rendering.
- **Adafruit SSD1306:** OLED display driver.
- **Keypad:** Matrix keypad interface.

> [!NOTE]  
> The **Wire** library (I2C communication) is bundled with the Arduino IDE, and **string.h** comes from the C standard library, so neither needs to be installed separately.

### Installation

1. Clone the repository:

    ```bash
    git clone https://github.com/avieira-dev/keylock.git
    ```

2. Open the Arduino IDE.
3. Install the required libraries through the **Library Manager**.
4. Open the `keylock.ino` file.
5. Connect your Arduino Uno to your computer.
6. Select **Arduino Uno** as the board and choose the correct serial port.
7. Upload the sketch to the board.

---

## Usage

Once the system starts, the OLED display prompts you to enter an **8-digit password**.

### Keypad Controls

| Key     | Function                      |
|:--------|:------------------------------|
| `0`–`9` | Enter numeric digits          |
| `C`     | Delete the last entered digit |
| `D`     | Clear the entire input        |
| `#`     | Submit the password           |
| `*`     | No assigned function          |

### Password Configuration

The password is currently defined directly in the source code:

```cpp
const char password[] = "70707070";
```

To use a different password, change this value to any other 8-digit string.

> [!WARNING]  
> **Security notice:** The password is stored **in plain text inside the firmware source code**. This is acceptable for an educational project, but it is **not suitable for production-grade** access control systems.

### Authentication Results

| Result      | Behavior                                                                                       |
|:------------|:-----------------------------------------------------------------------------------------------|
| **Success** | The green LED turns on and the display indicates successful authentication.                    |
| **Error**   | The red LED turns on, the display indicates failed authentication, and the buzzer beeps twice. |

> [!NOTE]  
> The result screen stays visible for **10 seconds** before the system returns to the password input state.

---

## System Architecture

KeyLock uses a **state-based architecture** to organize its application logic.

### Application States

The `States` enumeration defines the three main application states:

| State     | Description                         |
|:----------|:------------------------------------|
| `UINPUT`  | Waits for user password input       |
| `SUCCESS` | Indicates successful authentication |
| `ERROR`   | Indicates failed authentication     |

### Buzzer States

The `Beeps` enumeration controls the non-blocking buzzer sequence:

| State    | Description                    |
|:---------|:-------------------------------|
| `OFF`    | Buzzer is inactive             |
| `FIRST`  | First beep is playing          |
| `GAP`    | Interval between the two beeps |
| `SECOND` | Second beep is playing         |

### Non-blocking Timing

The project uses `millis()` to manage time-dependent operations, including:

- Duration of the authentication result screen.
- Buzzer activation and deactivation.
- Interval between consecutive beeps.

This approach keeps the main loop free, so the system can keep processing input and logic while timers are running.

---

## Project Structure

```text
keylock/
├── assets/
│   └── hardware-setup.png
├── keylock.ino
├── LICENSE
└── README.md
```

---

## Roadmap

| Feature                                                | Status                      |
|:-------------------------------------------------------|:----------------------------|
| Integrate the Arduino Uno with the hardware components | ████████████████████ `100%` |
| Implement matrix keypad input                          | ████████████████████ `100%` |
| Implement OLED display output                          | ████████████████████ `100%` |
| Implement password authentication                      | ████████████████████ `100%` |
| Implement LED status indicators                        | ████████████████████ `100%` |
| Implement non-blocking buzzer feedback                 | ████████████████████ `100%` |
| Implement state-based application flow                 | ████████████████████ `100%` |
| Improve code organization and modularity               | ░░░░░░░░░░░░░░░░░░░░ `0%`   |
| Explore additional security mechanisms                 | ░░░░░░░░░░░░░░░░░░░░ `0%`   |
| Implement persistent password configuration            | ░░░░░░░░░░░░░░░░░░░░ `0%`   |

---

## Author

**Alexandre Vieira**  
GitHub: [@avieira-dev](https://github.com/avieira-dev)

---

## License

Distributed under the `MIT License`. See the [LICENSE](LICENSE) file for details.
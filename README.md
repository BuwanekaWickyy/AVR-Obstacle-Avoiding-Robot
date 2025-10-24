# AVR Obstacle-Avoiding Robot

This project demonstrates the fundamental concepts of autonomous robotics on an AVR platform by implementing basic obstacle avoidance using an ultrasonic sensor and two DC motors.

##  Features

* **Obstacle Avoidance:** Uses a simple distance check to trigger a turn when an object is too close.
* **DC Motor Control:** Employs **Fast PWM** on Timer/Counter1 for variable speed control of two motors.
* **Ultrasonic Sensing:** Implements a software-based pulse-width measurement method to read the distance from an ultrasonic sensor (e.g., HC-SR04).

##  Hardware & I/O Mapping

The code targets an ATmega328P (like on an Arduino Nano/Uno).

| AVR Pin/Port | Purpose | Configuration |
| :--- | :--- | :--- |
| **PD2, PD3, PD4, PD5** | Motor Direction Control (via H-bridge) | Output ($\text{DDRD}$ set) |
| **PB1 (OC1A/D9)** | Left Motor PWM Speed | Output ($\text{DDRB}$ set) |
| **PB2 (OC1B/D10)** | Right Motor PWM Speed | Output ($\text{DDRB}$ set) |
| **PB4** | Ultrasonic $\text{TRIG}$ Pin | Output ($\text{DDRB}$ set) |
| **PB0** | Ultrasonic $\text{ECHO}$ Pin | Input ($\text{PINB}$ read) |

##  Timer/Counter1 (PWM) Configuration

Timer/Counter1 is configured to control motor speed.

| Register/Setting | Value/Bit | Explanation |
| :--- | :--- | :--- |
| **Mode** | $\text{WGM13:0} = 1110b$ | **Fast PWM** (TOP = ICR1) |
| **Prescaler** | $\text{CS11}$ | **clk/8** ($\text{2,000,000}$ counts/sec) |
| **TOP (ICR1)** | $\text{ICR1} = 4000$ | Sets PWM base frequency (500 Hz). |
| **Speed** | $\text{OCR1A}=2000, \text{OCR1B}=2000$ | Motors set to $\mathbf{50\%}$ duty cycle. |

##  Avoidance Logic (`forward` function)

The robot's behavior is managed within the `forward()` function:

### 1. Distance Measurement
* The $\text{TRIG}$ pulse sequence is generated on $\text{PB4}$.
* The code then enters a loop to **count ($\text{x++}$) the time** the $\text{ECHO}$ pin ($\text{PB0}$) remains high. The value of $\text{x}$ is proportional to the distance.
* **Threshold:** A count of $\text{x} < 3000$ indicates an obstacle is close (the exact physical distance depends on clock cycles per loop iteration, but 3000 is the arbitrary trip point).

### 2. Motor Actions
| Condition | Distance ($\text{x}$) | Action | Code Logic |
| :--- | :--- | :--- | :--- |
| **Obstacle Detected** | $\text{x} < 3000$ | **Avoidance Maneuver** (Stop, then Turn Right) | $\text{PORTD}$ writes for stop and delayed turn. |
| **Path Clear** | $\text{x} \geq 3000$ | **Drive Forward** | $\text{PORTD = \_BV (PD4) | \_BV (PD2)}$ |

The avoidance maneuver involves a stop, followed by a turn:
1.  **Stop:** `PORTD = PORTD & !(\_BV(PD4) | \_BV(PD2))` and `PORTD = \_BV(PD5) | \_BV(PD3)` (This sequence is complex and might be implementing a specific brake/direction combination).
2.  **Turn:** `PORTD = \_BV(PD5)` (Only $\text{PD5}$ high) for 1 second.

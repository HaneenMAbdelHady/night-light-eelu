# Automatic Night Light

## Project Information
**Project Name:** Automatic Night Light

**Course:** Embedded Systems - EELU

**Board:** Arduino UNO

## Team Members
- H. AbdelHady
- Ashraqat
- Fares
- Efraim
- Mohamed

## Tinkercad Simulation
[Open NightLight_v0 Simulation](https://www.tinkercad.com/things/8ECjPIej6Pr-nightlightv0?sharecode=Bz221jc4IXwESY3aDKLnuHVHrMU2qen6Fp7j8QGV82w)

## Project Description
Automatic Night Light is an embedded system that controls an LED based on the surrounding light intensity. An LDR measures the ambient light, a potentiometer sets the darkness threshold, and the Arduino turns the LED on when it gets dark. Hysteresis, averaging, and a confirm delay prevent flickering and false triggers.

## Hardware
| Part | Connection |
|---|---|
| Arduino UNO | Main controller |
| LDR + 10k resistor | Voltage divider: 5V - LDR - A0 - 10k - GND |
| Potentiometer 10k | 5V - wiper to A1 - GND |
| LED + 220 ohm | D9 - 220 ohm - LED - GND |

## Behavior
- LED turns ON when light < threshold - 40
- LED turns OFF when light > threshold + 40
- Inside this band the LED keeps its previous state (hysteresis)
- A change must hold for 300 ms before the LED switches
- The LED fades in and out using PWM on pin 9

## Project Files
- `nightlight/nightlight.ino`: Final Arduino sketch (v1.0).

## How to Run
1. Open the Tinkercad link above and click **Start Simulation**.
2. Open the **Serial Monitor** (or Serial Plotter) to see the readings.
3. Click the LDR and change the light level. The LED turns on when it is dark.
4. Turn the potentiometer to change the darkness threshold.

### On real hardware
1. Install Arduino IDE.
2. Open `nightlight/nightlight.ino`.
3. Select **Arduino UNO** as the board and the correct **Port**.
4. Click **Verify**, then **Upload**.
5. Open the Serial Monitor at **9600 baud**.

## Branches
- `main`: stable version
- `dev`: development
- `docs`: documentation

## Project Status
Code complete. Circuit, testing, and report in progress.

# Gas Leakage Detection and Alert System

An Arduino UNO educational prototype demonstrating threshold-based monitoring and warning alerts using simulated analog sensor readings. The current version is simulation-only; real sensor integration is a future supervised laboratory activity.

## Features

- Analog input monitoring using the Arduino UNO 10-bit ADC (0–1023).
- Green LED for normal demo readings; red LED and audible alert for high readings.
- Serial monitor output at 9600 baud, updated every 500 ms.
- Adjustable input using a virtual potentiometer.
- Repeatable tests, including threshold boundaries and return to normal.

## Technologies

Arduino UNO (ATmega328P), Arduino C/C++, ADC, GPIO, UART-based serial monitoring and Wokwi.

## Architecture

```mermaid
flowchart LR
    A[Virtual sensor input] --> B[Arduino UNO / ADC]
    B --> C[LED indicators]
    B --> D[Piezo buzzer]
    B --> E[Serial monitor]
```

## Program flowchart

```mermaid
flowchart TD
    S([Start]) --> I[Initialize pins and serial]
    I --> A[Read virtual potentiometer]
    A --> C{Reading >= 400?}
    C -->|No| D[Green LED ON / Red LED and buzzer OFF]
    C -->|Yes| E[Red LED and buzzer ON / Green LED OFF]
    D --> F[Print reading to serial monitor]
    E --> F
    F --> G[Delay 500 ms]
    G --> A
```

## Circuit connection diagram

![Labeled Arduino UNO wiring diagram for the simulated gas leakage detector](docs/circuit-diagram.svg)

[Open full-size circuit diagram](docs/circuit-diagram.svg)

## Simulation components and connections

| Component | Connection |
| --- | --- |
| Virtual 10k potentiometer | SIG → A0, VCC → 5V, GND → GND |
| Green LED | D7 through 220Ω resistor; cathode → GND |
| Red LED | D8 through 220Ω resistor; cathode → GND |
| Piezo buzzer | Positive (2) → D9; negative (1) → GND |

The potentiometer is a safe stand-in for the gas sensor signal. The threshold of 400 is an arbitrary demonstration value in ADC counts, not ppm or a gas safety limit.

## Repository contents

- [Arduino sketch](sketch.ino)
- [Wokwi circuit configuration](diagram.json)
- [Circuit wiring diagram](docs/circuit-diagram.svg)
- [Desktop C++ tests](tests/host_test.cpp)
- [Executed test results](docs/host-test-results.txt)

## Run the Wokwi simulation

1. Open [a new Arduino UNO project](https://wokwi.com/projects/new/arduino-uno).
2. Replace the contents of `sketch.ino` with the file from this repository.
3. Replace the contents of `diagram.json` with the file from this repository.
4. Click Start Simulation (green play button).
5. Turn the virtual potentiometer and observe the LEDs, buzzer and serial monitor.
6. Save the Wokwi project to your own account and optionally add the share URL and your actual simulation screenshots here.

## Expected behavior

| ADC reading | Green LED | Red LED | Buzzer | Status |
| ---: | --- | --- | --- | --- |
| 200 | ON | OFF | OFF | NORMAL |
| 399 | ON | OFF | OFF | NORMAL |
| 400 | OFF | ON | ON | WARNING |
| 800 | OFF | ON | ON | WARNING |
| 250 (after warning) | ON | OFF | OFF | NORMAL |

## Verification

The actual sketch was compiled and executed on a desktop C++ compiler with mocked Arduino functions. All eight host tests passed; see [the test log](docs/host-test-results.txt). This verifies control logic, serial messages and output commands, not AVR compilation, live Wokwi operation or real hardware. Those checks are still pending.

To repeat the host tests on a system with g++:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic tests/host_test.cpp -o host_test
./host_test
```

## Applications and learning objectives

The project illustrates monitoring and alert logic relevant to embedded systems, industrial monitoring concepts and IoT dashboards. It is not intended for deployment as a real alarm.

## Future work

- Run and document the Wokwi simulation.
- Add LCD display and warning history.
- Explore ESP32-based notifications with simulated readings.
- Consider sensor integration in a supervised electronics lab.

## Safety and limitations

This is a learning project, not a certified gas alarm. It does not measure actual gas concentration or establish that an area is safe. Do not use it for household safety, release combustible gas, use a flame or generate smoke to test it. Use certified gas detection equipment for real safety needs.

## References

- [Wokwi Arduino UNO](https://docs.wokwi.com/parts/wokwi-arduino-uno)
- [Wokwi potentiometer](https://docs.wokwi.com/parts/wokwi-potentiometer)
- [Wokwi diagram format](https://docs.wokwi.com/diagram-format)
- [Wokwi buzzer](https://docs.wokwi.com/parts/wokwi-buzzer)



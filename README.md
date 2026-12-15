# C Embedded Sensor Simulator

A small embedded-style C project that simulates a temperature sensor,
calculates a moving average and triggers an LED warning above a threshold.

## Features
- Clean module structure (`sensor.h` / `sensor.c` / `main.c`)
- Threshold warning logic, input validation, unit tests
- Makefile build with strict compiler warnings (`-Wall -Wextra`)

## Usage
```bash
make && ./sensor
make test
```

## Skills shown
C, embedded programming, modular design, Make, testing

## Author
Ayoub Chafi — Applied Artificial Intelligence, specialisation Embedded Systems

## Signal filtering and states

A moving-average filter smooths noisy readings. The filtered value drives
a simple state machine: NORMAL, WARNING (above 28 C) and ALARM (above 32 C),
like an LED warning on a microcontroller.

## Architecture

```text
sensor readings -> moving-average filter -> state machine -> LED warning
```

## Build and test

```bash
make && ./sensor
make test
```

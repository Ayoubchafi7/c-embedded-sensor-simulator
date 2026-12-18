# C Embedded Sensor Simulator

An embedded-style C project that simulates a temperature sensor, smooths
the readings with a moving-average filter and drives a warning state
machine — the same logic that would run on a microcontroller, tested on a
normal computer without hardware.

## What it does

- Simulates temperature readings in a clean module structure
  (`sensor.h` / `sensor.c` / `main.c`)
- Smooths noisy readings with a moving-average filter
- Drives a state machine from the filtered value:
  **NORMAL**, **WARNING** above 28 °C, **ALARM** above 32 °C,
  like an LED warning on a microcontroller
- Validates input and builds with strict compiler warnings
  (`-Wall -Wextra`)
- Unit tests for the filter and the state transitions

## Architecture

```text
sensor readings -> moving-average filter -> state machine -> LED warning
```

## Build and run

```bash
make && ./sensor
```

## Example output

```text
$ make && ./sensor
Reading 1: 21.5 C (filtered 21.5 C) -> NORMAL
Reading 2: 22.0 C (filtered 21.8 C) -> NORMAL
Reading 3: 24.5 C (filtered 22.7 C) -> NORMAL
Reading 4: 27.0 C (filtered 23.8 C) -> NORMAL
Reading 5: 29.5 C (filtered 24.9 C) -> NORMAL
Reading 6: 31.0 C (filtered 26.8 C) -> NORMAL
Reading 7: 33.0 C (filtered 29.0 C) -> WARNING LED WARNING
Average: 26.9 C
```

![Example output](docs/images/example_output.png)

## Run tests

```bash
make test
```

## What I learned

- Why raw sensor values are filtered before a decision is made
- How a state machine keeps embedded logic clear and testable
- Writing C in modules with headers, like firmware projects do

## Next steps

- Ring buffer for the last readings
- Hardware abstraction layer (HAL) to separate sensor access from logic
- Unity test framework

## Author

Ayoub Chafi — Applied Artificial Intelligence, specialisation
KI & Embedded Systems, FH Westküste

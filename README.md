# SolarCharge — Solar-Powered Wireless EV Charging Controller

<img width="625" height="519" alt="Solarcharge-wireless-ev" src="https://github.com/user-attachments/assets/66b84c6e-c47d-45eb-af8f-d0edacd78bfc" />
<img width="1046" height="704" alt="Solarcharge-wireless-ev (2)" src="https://github.com/user-attachments/assets/24da4cf9-8ba4-4106-a93d-3ae6043b6c44" />



A C-first embedded control and monitoring project based on the supplied **Wireless EV Charging System** brief. It models the solar/battery/receiver monitoring path, evaluates operating interlocks, produces serial-style JSON telemetry and includes an ATmega328P embedded-C reference firmware plus a portable C11 simulator and automated tests.

> **Scope and safety:** This repository implements the controller/monitoring software, not a complete high-power wireless charger. The inverter, resonant compensation, transmitter/receiver power coils, rectifier and EV battery charger require separate electrical engineering and validation. Never connect this reference firmware directly to mains or a traction battery.

## Problem and approach

The source brief describes a solar panel charging a battery, a regulated DC supply feeding a transmitter-coil power stage, a receiver coil under a vehicle, rectification on the vehicle side, and an ATmega controller with voltage sensing and LCD. SolarCharge provides the embedded monitoring/control layer for that concept. The controller enables a low-voltage driver interlock only when solar, battery and receiver readings are within configured limits, a vehicle is detected and the emergency stop is inactive.

## Features

- Portable C11 control-decision library shared by the simulator and tests.
- ATmega328P firmware in Embedded C using ADC, GPIO and HD44780 4-bit LCD routines.
- Operating states for charging, idle, waiting for vehicle, low solar, battery limit and fault.
- Fail-safe output default: driver-enable remains low for invalid readings, emergency stop and over-voltage conditions.
- JSON telemetry formatter for integration with a future UART/PC logger.
- CMake build, strict compiler warnings and CTest test suite.
- Prototype concept photographs and architecture documentation.

## Architecture

```text
Solar panel -> charge controller -> battery -> regulated DC bus -> isolated inverter
                                                              -> transmitter coil )) (( receiver coil
                                                              -> rectifier/DC-DC -> EV demo load

Voltage sensors + vehicle detection + E-stop -> ATmega328P -> LCD / driver interlock
                                               -> optional UART telemetry
```

See [docs/architecture.md](docs/architecture.md), [docs/hardware-and-calibration.md](docs/hardware-and-calibration.md), and [docs/validation-plan.md](docs/validation-plan.md).

## Technology

- C11 portable controller and host simulator
- Embedded C for ATmega328P
- GCC / AVR-GCC
- CMake and CTest
- HD44780-compatible 16x2 LCD interface

There is no Python, JavaScript, web dashboard or Arduino `.ino` application in this C edition.

## Repository layout

```text
solarcharge-wireless-ev-c/
├── .github/workflows/ci.yml
├── demo/                       # Illustrative prototype images
├── docs/                       # Architecture, wiring and validation
├── firmware/atmega328p/main.c   # Embedded-C firmware reference
├── include/solarcharge/         # Public C interfaces
├── src/                         # Portable C logic and simulator
├── tests/                       # C unit tests
├── CMakeLists.txt
├── LICENSE
└── README.md
```

## Prerequisites

- GCC or Clang with C11 support
- CMake 3.16+
- Make or Ninja
- Optional: `avr-gcc` and `avr-libc` for the ATmega328P firmware

## Build and run the host simulator

Linux/macOS/Git Bash:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
./build/solarcharge_sim
```

On Windows, run `build\\solarcharge_sim.exe` from the build directory (or use the generated Visual Studio executable path).

The simulator prints one JSON telemetry record. To exercise a battery over-voltage fault:

```bash
./build/solarcharge_sim --fault-demo
```

The fault demonstration exits with status code `2`, because the controller reports a latched fault.

## Run tests

```bash
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Build the ATmega328P firmware

After verifying the actual board pin mapping and sensor-divider ratios, compile with AVR-GCC:

```bash
avr-gcc -std=c11 -Os -Wall -Wextra -mmcu=atmega328p -DF_CPU=16000000UL \
  -o solarcharge.elf firmware/atmega328p/main.c
avr-objcopy -O ihex -R .eeprom solarcharge.elf solarcharge.hex
```

The source includes a reference pin plan and calibration constants. **Review `docs/hardware-and-calibration.md` before wiring** and verify it against your exact board revision.

## Telemetry format

A record resembles:

```json
{"solar_v":18.20,"battery_v":13.10,"receiver_v":8.40,"vehicle_detected":true,"coil_enable":true,"state":"CHARGING","reason":"Operating conditions satisfied"}
```

This format is emitted by the portable C telemetry formatter. The AVR reference firmware currently drives the LCD and interlock; UART transmission can be added for a selected board and serial protocol.

## Configuration

Portable controller thresholds are defined by `sc_default_limits()` in `src/charge_controller.c`. Firmware thresholds and divider ratios are defined at the top of `firmware/atmega328p/main.c`. Recalibrate these values for the actual battery chemistry, sensor circuit and board. Do not treat the demonstration thresholds as a battery-management system.

## Troubleshooting

- **CMake cannot find a compiler:** install GCC/Clang and rerun CMake from a clean `build/` directory.
- **AVR headers missing:** install AVR-GCC and AVR-LibC; host CMake does not compile the AVR-specific source.
- **Voltage readings differ:** verify divider ratio, ADC reference, resistor tolerances, grounding and calibration.
- **Driver enable never asserts:** check vehicle-detect polarity, E-stop wiring, all voltage thresholds and the physical interlock circuit.
- **LCD garbled:** verify HD44780 4-bit wiring, contrast, timing and pin assignments.

## Limitations and next engineering steps

- No high-power inverter or resonant coil driver is implemented here.
- No closed-loop current regulation, battery charge profile, thermal model or foreign-object detection is implemented.
- The reference firmware requires board-specific pin-map reconciliation before hardware use.
- Add watchdog, brown-out handling, ADC filtering, sensor plausibility diagnostics, nonvolatile fault logs and hardware-in-the-loop tests for a product design.
- Validate EMC, electrical safety, thermal performance, coil alignment, efficiency and applicable charging standards independently.

## License

MIT. See [LICENSE](LICENSE).

# Validation plan

1. Build the portable C11 library and simulator with GCC/Clang warnings enabled.
2. Run CTest; tests cover nominal charging, missing vehicle, low solar, battery over-voltage, emergency stop, weak receiver coupling, invalid floating-point input, null input and telemetry formatting.
3. Compile the AVR target separately with avr-gcc after verifying board pin mapping and divider constants.
4. Bench-test each ADC channel using a current-limited source and verify LCD readings against a calibrated meter.
5. Verify the emergency-stop input physically disables the driver-enable line independent of application state.
6. Validate the power stage separately with an isolated low-voltage source, dummy load, thermal monitoring and current-limited instrumentation.

No high-power wireless charging efficiency, road-speed charging, vehicle battery charging or regulatory compliance is claimed by this software-only repository.

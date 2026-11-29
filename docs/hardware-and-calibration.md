# Hardware and calibration

## Controller pin plan

| Signal | ATmega328P pin | Purpose |
|---|---|---|
| Solar divider | ADC0 / PC0 | Solar input voltage sense |
| Battery divider | ADC1 / PC1 | Battery voltage sense |
| Receiver rectifier sense | ADC2 / PC2 | Receiver-side DC sense |
| Vehicle detect | PD2 | Active-low presence switch/sensor |
| Emergency stop | PD3 | Active-low hardware stop input |
| Driver enable | PB0 | Low-voltage interlock output |
| LCD RS / E | PC3 / PC4 | HD44780 control |
| LCD D4..D7 | PD4..PD7 | HD44780 data |

The firmware uses separate pins for ADC sensing, LCD, vehicle detection, emergency stop and driver interlock. Confirm that the selected ATmega328P package/board exposes these pins and that no bootloader or peripheral function conflicts with them before wiring.

## Voltage divider calibration

The firmware converts ADC counts to voltage using `ADC_REFERENCE_V` and per-channel `*_DIVIDER_RATIO` constants. Set each ratio to `(Rtop + Rbottom) / Rbottom` for the actual divider. Ensure the ADC pin never exceeds AVCC and use suitable input protection, filtering, common grounding and resistor power ratings. Calibrate with a current-limited bench supply and a verified multimeter.

## Safety boundary

This project is a low-voltage educational control/monitoring implementation. Do not connect the firmware output directly to a mains circuit, traction battery, or high-power coil. Use a separately engineered isolated inverter, resonant compensation network, rectifier, current limiting, thermal protection, foreign-object detection, shielding, fusing and hardware interlocks. The software coil-enable is not a safety-rated function. Start testing with a low-voltage dummy load and no exposed energized coils.

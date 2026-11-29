# System architecture

```text
Solar panel -> solar charge controller -> protected battery
                                      -> regulated DC bus
                                      -> isolated resonant inverter/driver
                                      -> road transmitter coil )) (( vehicle receiver coil
                                      -> rectifier + DC/DC charger -> EV demonstration load

Voltage dividers + vehicle sensor + E-stop -> ATmega328P -> LCD + driver interlock
                                             |-> UART telemetry (optional host monitor)
```

The C11 host library contains portable decision logic and JSON telemetry formatting. The ATmega328P firmware is a separate embedded-C target that samples ADC channels, displays status and drives a low-voltage enable interlock. High-frequency resonant power electronics are outside this software repository and require independent electrical design and validation.

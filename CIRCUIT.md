# Circuit: Smart Irrigation System

## Components

| Qty | Part | Notes |
| --- | --- | --- |
| 1 | Arduino Uno | Any ATmega328P board works |
| 1 | Soil moisture sensor + comparator board | Use the analog output (AO) |
| 1 | 1-channel 5V relay module | Usually active LOW |
| 1 | 16x2 LCD with I2C backpack (PCF8574) | Address 0x27 or 0x3F |
| 1 | Mini DC submersible pump (3–6V) | Powered from its own supply, not the Arduino |
| 1 | External supply for pump | e.g. 4x AA battery pack or 5V adapter |
| 1 | DHT11 sensor (optional) | Only if `ENABLE_WEATHER 1` |
| – | Jumper wires, breadboard, small water tube | |

## Wiring

| From | To | Wire |
| --- | --- | --- |
| Soil sensor VCC | Arduino 5V | red |
| Soil sensor GND | Arduino GND | black |
| Soil sensor AO | Arduino **A0** | yellow |
| Relay VCC | Arduino 5V | red |
| Relay GND | Arduino GND | black |
| Relay IN | Arduino **D2** | orange |
| LCD I2C VCC | Arduino 5V | red |
| LCD I2C GND | Arduino GND | black |
| LCD I2C SDA | Arduino **A4** (SDA) | blue |
| LCD I2C SCL | Arduino **A5** (SCL) | green |
| Pump supply + | Relay **COM** | red |
| Relay **NO** | Pump + | red |
| Pump − | Pump supply − | black |
| DHT11 VCC / GND / DATA (optional) | 5V / GND / **D4** | |

## Block diagram

```
                     +------------------+
 Soil sensor AO ---->| A0               |
                     |                  |        +-----------+
 DHT11 DATA -------->| D4 (optional)    |  D2 -->| Relay IN  |
                     |   Arduino Uno    |        |           |
 LCD SDA <---------->| A4               |        | COM  NO   |
 LCD SCL <-----------| A5               |        +--+----+---+
                     +------------------+           |    |
                                                    |    +----> Pump (+)
                          Pump supply (+) ----------+
                          Pump supply (-) ----------------------> Pump (-)
```

## Safety notes

- Never power the pump from the Arduino 5V pin. Motors draw more current than the board can supply and can reset or damage it.
- Keep water away from the Arduino and the relay board.
- This build is low voltage only. Do not switch mains (230V/120V) pumps without proper training and an enclosed, rated relay.

## Calibrating the sensor

1. Upload the code and open **Tools > Serial Monitor** at 9600 baud.
2. Note the `moisture=` value with the sensor in dry air, in dry soil, and in freshly watered soil.
3. Set `DRY_THRESHOLD`, `STOP_THRESHOLD` and `WET_THRESHOLD` in the code to fit your readings.

# Smart Irrigation System (Arduino + Soil Moisture Sensor)

An IoT irrigation controller that waters a field only when the soil needs it. A soil moisture sensor tells an Arduino Uno when the soil is dry, the Arduino switches a water pump on through a relay, and a 16x2 LCD shows the pump status and moisture level.

> B.Tech ECE Social Relevant Project, Sree Vidyanikethan Engineering College (2019–2023).
> Team project, 5 members, under the supervision of Dr. T.V.S. Gowtham Prasad.
> This repo holds a cleaned-up version of our base code and circuit, shared for learning.

## The problem

Farmers usually water on a fixed schedule ("every 2 days") instead of by what the soil actually needs. That wastes water, and when the farmer is away, the crop can dry out.

## How it works

```
Read soil moisture (A0)
        |
        v
Is the soil dry (reading > 950)? --yes--> Pump ON  (relay on D2)
        |                                    |
        no                                   v
        |                     Keep watering until reading < 900
        v                                    |
     Pump OFF  <-----------------------------+
        |
        v
Show "MOTOR IS ON/OFF" and "MOISTURE : LOW/MID/HIGH" on the LCD
```

The gap between the start (950) and stop (900) values stops the pump from switching on and off rapidly around one value.

**Optional weather check:** our project title also covers weather conditions. Set `ENABLE_WEATHER 1` and add a DHT11 sensor, and the system skips watering when humidity is high enough that rain is likely.

## Results from our project report

| | Manual irrigation | Smart irrigation |
| --- | --- | --- |
| Water requirement | 25 litres/day | 10 litres/day |
| Irrigation time | 4 hours | 2 hours |

These were calculated for a field with 800 drippers and a 160 L/hour lateral flow rate.

## Repo layout

```
smart-irrigation-iot/
├── smart_irrigation/
│   └── smart_irrigation.ino   # Arduino code
├── wokwi/
│   ├── diagram.json           # circuit for the online simulator
│   └── libraries.txt
├── CIRCUIT.md                 # parts list, wiring table, safety notes
└── README.md
```

## Run it on real hardware

1. Build the circuit from [CIRCUIT.md](CIRCUIT.md).
2. Install the **Arduino IDE** and, from Library Manager, **LiquidCrystal I2C** (Frank de Brabander).
3. Open `smart_irrigation/smart_irrigation.ino`, select **Board: Arduino Uno**, and upload.
4. Open Serial Monitor at 9600 baud and calibrate the thresholds for your soil.

## Try it without hardware

You can run the circuit in your browser with the free [Wokwi](https://wokwi.com) Arduino simulator:

1. Create a new **Arduino Uno** project on Wokwi.
2. Paste `smart_irrigation.ino` into `sketch.ino`, and replace `diagram.json` and `libraries.txt` with the files from the `wokwi/` folder.
3. Press play. The **potentiometer stands in for the soil sensor**: turn it up to make the soil "dry". The blue **PUMP** LED lights when the pump would run.

## Future work

- Send readings to a phone app over Wi-Fi (ESP32 or ESP8266)
- Crop-specific thresholds chosen from the app
- Scheduled pesticide spraying
- Solar power for remote fields
- Soil nutrient sensing to recommend crops and fertilizer

## Team

K. Hashini, M. Tharun, M. Avinash Reddy, M. Kamakshi Nischitha, M. Chandrasekhar

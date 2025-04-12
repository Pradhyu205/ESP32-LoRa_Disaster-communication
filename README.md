# LoRa Sensor Transmitter (ESP32)

An ESP32-based LoRa transmitter that sends environmental and location data over 433 MHz. Transmission can be toggled with a button and is triggered automatically during gas or high-temperature emergencies.

## Features

- Temperature and humidity monitoring (DHT11)
- Gas level monitoring (analog sensor)
- GPS location and UTC time (u-blox NEO-6M via TinyGPS++)
- LoRa transmission at 433 MHz with sync word `0xF3`
- Button toggles transmission on/off
- Automatic emergency transmission when gas > 2500 (raw ADC) or temperature > 65 °C
- Packet sent every 3 seconds

## System Architecture

![ESP32 LoRa Transmitter and Receiver Architecture](docs/architecture.png)

The transmitter node (ESP32 + NEO-6M GPS, DHT11, gas sensor, push button + LoRa module) sends data wirelessly over LoRa to a receiver node (LoRa module + ESP32), which outputs the data to a station receiver.

## Hardware

| Component | ESP32 Pin |
|---|---|
| LoRa SS (NSS) | GPIO 5 |
| LoRa RST | GPIO 14 |
| LoRa DIO0 | GPIO 33 |
| LoRa SCK / MISO / MOSI | Default SPI (18 / 19 / 23) |
| NEO-6M TX (to ESP32 RX2) | GPIO 16 |
| NEO-6M RX (to ESP32 TX2) | GPIO 17 |
| DHT11 data | GPIO 22 |
| Gas sensor (analog) | GPIO 35 |
| Push button | GPIO 13 (to GND, internal pull-up) |

## Libraries

Install via Arduino Library Manager:

- [LoRa](https://github.com/sandeepmistry/arduino-LoRa) by Sandeep Mistry
- [TinyGPSPlus](https://github.com/mikalhart/TinyGPSPlus)
- [DHT sensor library](https://github.com/adafruit/DHT-sensor-library) by Adafruit

## Usage

1. Wire the hardware as in the table above.
2. Open `LoRa_Sensor_Transmitter.ino` in the Arduino IDE (ESP32 board package installed).
3. Select your ESP32 board and port, then upload.
4. Press the button to start or stop transmission. Emergency conditions force transmission on.

## Packet Format

```
Packet <n>: Temp:<°C>C, Humidity:<%>%[, Gas:<value>], Lat:<lat>, Lon:<lon>TIME IN UTC: <YYYY/M/D h:m:s>
```

If there is no GPS fix, the location section is replaced with `, No GPS Fix`. The `Gas` field only appears during a gas emergency.

## Author

Pradhyumna D Rao

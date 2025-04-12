# ESP32 LoRa Disaster Communication

A two-node LoRa link built on ESP32 boards. The **transmitter** monitors temperature, humidity, gas level and GPS position and sends them over 433 MHz. The **receiver** picks up each packet and prints it, with its signal strength (RSSI), to a serial monitor.

Transmission can be toggled with a push button and starts automatically during gas or high-temperature emergencies.

## Repository Structure

```
.
├── transmitter/
│   └── transmitter.ino    # Sensor node: DHT11, gas sensor, NEO-6M GPS, LoRa TX
├── receiver/
│   └── receiver.ino       # Station node: LoRa RX, prints packets + RSSI over serial
├── docs/
│   └── architecture.png
└── README.md
```

## Features

**Transmitter**
- Temperature and humidity monitoring (DHT11)
- Gas level monitoring (analog sensor)
- GPS location and UTC time (u-blox NEO-6M via TinyGPS++)
- Button toggles transmission on/off
- Automatic emergency transmission when gas > 2500 (raw ADC) or temperature > 65 °C
- Packet sent every 3 seconds

**Receiver**
- Receives LoRa packets and prints them to the serial monitor
- Reports RSSI for every packet

**Radio settings (must match on both nodes):** 433 MHz, sync word `0xF3`.

## System Architecture

![ESP32 LoRa Transmitter and Receiver Architecture](docs/architecture.png)

The transmitter node (ESP32 + NEO-6M GPS, DHT11, gas sensor, push button + LoRa module) sends data wirelessly over LoRa to a receiver node (LoRa module + ESP32), which outputs the data to a station PC over serial.

## Hardware

### Transmitter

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

### Receiver

| Component | ESP32 Pin |
|---|---|
| LoRa SS (NSS) | GPIO 5 |
| LoRa RST | GPIO 14 |
| LoRa DIO0 | GPIO 33 |
| LoRa SCK / MISO / MOSI | Default SPI (18 / 19 / 23) |

The receiver connects to the station PC over USB serial.

## Libraries

Install via Arduino Library Manager:

- [LoRa](https://github.com/sandeepmistry/arduino-LoRa) by Sandeep Mistry (both nodes)
- [TinyGPSPlus](https://github.com/mikalhart/TinyGPSPlus) (transmitter)
- [DHT sensor library](https://github.com/adafruit/DHT-sensor-library) by Adafruit (transmitter)

## Usage

1. Wire both nodes as in the tables above.
2. In the Arduino IDE (ESP32 board package installed), open `transmitter/transmitter.ino`, select your board and port, and upload.
3. Open `receiver/receiver.ino` on the second ESP32 and upload it.
4. Open the receiver's serial monitor at **115200 baud**.
5. Press the button on the transmitter to start or stop transmission. Emergency conditions force transmission on.

## Packet Format

Transmitter output:

```
Packet <n>: Temp:<°C>C, Humidity:<%>%[, Gas:<value>], Lat:<lat>, Lon:<lon>TIME IN UTC: <YYYY/M/D h:m:s>
```

If there is no GPS fix, the location section is replaced with `, No GPS Fix`. The `Gas` field only appears during a gas emergency.

Receiver serial output:

```
Received packet '<packet text>' with RSSI <dBm>
```

## Contributors

Built as a team project by:

- [Pradhyumna D Rao](https://github.com/Pradhyu205)
- [Siva Subramanian B](https://github.com/SivaSubramanianB)

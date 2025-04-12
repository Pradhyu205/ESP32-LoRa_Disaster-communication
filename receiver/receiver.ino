/*
 * LoRa Receiver (ESP32)
 *
 * Listens for packets from the LoRa sensor transmitter (433 MHz) and prints
 * each packet, along with its signal strength (RSSI), to the serial monitor.
 *
 * Hardware: ESP32, LoRa module (SX127x)
 * Serial monitor baud rate: 115200
 *
 * Radio settings (frequency and sync word) must match the transmitter.
 */

#include <SPI.h>
#include <LoRa.h>

// ---------------- LoRa pins ----------------
#define LORA_SS    5
#define LORA_RST   14
#define LORA_DIO0  33
#define LORA_FREQ  433E6
#define LORA_SYNC  0xF3

void setup() {
  Serial.begin(115200);
  while (!Serial);
  Serial.println("LoRa Receiver");

  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);

  // Retry until the LoRa module responds
  while (!LoRa.begin(LORA_FREQ)) {
    Serial.println(".");
    delay(500);
  }
  LoRa.setSyncWord(LORA_SYNC);
  Serial.println("LoRa Initializing OK!");
}

void loop() {
  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    Serial.print("Received packet '");
    while (LoRa.available()) {
      String data = LoRa.readString();
      Serial.print(data);
    }
    Serial.print("' with RSSI ");
    Serial.println(LoRa.packetRssi());
  }
}

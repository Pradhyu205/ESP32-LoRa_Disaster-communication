/*
 * LoRa Sensor Transmitter (ESP32)
 *
 * Reads temperature, humidity, gas level and GPS position, and transmits
 * them over LoRa (433 MHz). Transmission is toggled with a push button and
 * is forced on automatically when a gas or over-temperature emergency
 * is detected.
 *
 * Hardware: ESP32, LoRa module (SX127x), DHT11, analog gas sensor,
 *           u-blox NEO-6M GPS (UART), push button
 */

#include <SPI.h>
#include <LoRa.h>
#include <TinyGPS++.h>
#include <DHT.h>

// ---------------- LoRa pins ----------------
#define LORA_SS    5
#define LORA_RST   14
#define LORA_DIO0  33
#define LORA_FREQ  433E6
#define LORA_SYNC  0xF3

// ---------------- GPS (UART2) ----------------
#define GPS_RX     16
#define GPS_TX     17
#define GPS_BAUD   9600

// ---------------- Sensors ----------------
#define DHT_PIN    22
#define DHT_TYPE   DHT11

const int gasSensorPin = 35;
const int buttonPin    = 13;

// ---------------- Thresholds ----------------
#define GAS_THRESHOLD   2500   // raw ADC value
#define TEMP_THRESHOLD  65.0   // degrees Celsius

// ---------------- Timing ----------------
#define SEND_INTERVAL_MS  3000
#define DEBOUNCE_MS       50

// ---------------- State ----------------
int  counter         = 0;
bool printing        = false;  // toggled by button
bool forcePrinting   = false;  // set by emergency conditions
bool gasEmergency    = false;
bool lastButtonState = HIGH;
unsigned long lastPrintTime = 0;

DHT dht(DHT_PIN, DHT_TYPE);
TinyGPSPlus gps;
HardwareSerial gpsSerial(2);

void setup() {
  Serial.begin(115200);
  gpsSerial.begin(GPS_BAUD, SERIAL_8N1, GPS_RX, GPS_TX);
  dht.begin();
  pinMode(buttonPin, INPUT_PULLUP);

  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);
  while (!LoRa.begin(LORA_FREQ)) {
    delay(10000);  // retry until the LoRa module responds
  }
  LoRa.setSyncWord(LORA_SYNC);
}

void loop() {
  // --- Button: toggle transmission on falling edge ---
  bool buttonState = digitalRead(buttonPin);
  if (lastButtonState == HIGH && buttonState == LOW) {
    printing = !printing;
    forcePrinting = false;
    delay(DEBOUNCE_MS);
  }
  lastButtonState = buttonState;

  // --- Feed GPS parser ---
  while (gpsSerial.available() > 0) {
    gps.encode(gpsSerial.read());
  }

  // --- Read sensors ---
  float temp     = dht.readTemperature();
  float humidity = dht.readHumidity();
  int   gasLevel = analogRead(gasSensorPin);

  // --- Emergency detection ---
  gasEmergency = (gasLevel > GAS_THRESHOLD);
  if (gasEmergency || temp > TEMP_THRESHOLD) {
    forcePrinting = true;
  }

  // --- Transmit packet ---
  if ((printing || forcePrinting) &&
      (millis() - lastPrintTime >= SEND_INTERVAL_MS)) {

    LoRa.beginPacket();
    LoRa.print("Packet ");
    LoRa.print(counter);
    LoRa.print(": Temp:");
    LoRa.print(temp);
    LoRa.print("C, Humidity:");
    LoRa.print(humidity);
    LoRa.print("%");

    if (gasEmergency) {
      LoRa.print(", Gas:");
      LoRa.print(gasLevel);
    }

    if (gps.location.isValid()) {
      LoRa.print(", Lat:");
      LoRa.print(gps.location.lat(), 6);
      LoRa.print(", Lon:");
      LoRa.print(gps.location.lng(), 6);
      LoRa.print("TIME IN UTC: ");
      LoRa.print(String(gps.date.year()) + "/" + String(gps.date.month()) + "/" +
                 String(gps.date.day()) + " " + String(gps.time.hour()) + ":" +
                 String(gps.time.minute()) + ":" + String(gps.time.second()));
    } else {
      LoRa.print(", No GPS Fix");
    }

    LoRa.endPacket();
    counter++;
    lastPrintTime = millis();
  }
}

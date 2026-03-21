#include "RF24.h"
#include <SPI.h>
#include "esp_bt.h"
#include "esp_wifi.h"

// --- ПИНЫ МОДУЛЯ 1 (SPI шина 1) ---
#define SCK1_PIN  36
#define MISO1_PIN 37
#define MOSI1_PIN 35
#define CE1_PIN   6
#define CSN1_PIN  21

// --- ПИНЫ МОДУЛЯ 2 (SPI шина 2) ---
#define SCK2_PIN  12
#define MISO2_PIN 13
#define MOSI2_PIN 11
#define CE2_PIN   4
#define CSN2_PIN  10

SPIClass *hspi = nullptr;
SPIClass *vspi = nullptr;

RF24 radio1(CE1_PIN, CSN1_PIN);
RF24 radio2(CE2_PIN, CSN2_PIN);

int ch = 45;

void initRadio(RF24 &radio, SPIClass *spi, const char* name) {
  if (radio.begin(spi)) {
    Serial.print(name); Serial.println(" готов.");
    radio.setAutoAck(false);
    radio.stopListening();
    radio.setRetries(0, 0);
    radio.setPALevel(RF24_PA_MAX, true);
    radio.setDataRate(RF24_2MBPS);
    radio.setCRCLength(RF24_CRC_DISABLED);
  } else {
    Serial.print("!!! ОШИБКА: "); Serial.println(name);
  }
}

void one(RF24 &radio) {
  radio.setChannel(random(90));
  delayMicroseconds(random(10, 30));
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("--- НЕПРЕРЫВНЫЙ РЕЖИМ ---");

  esp_bt_controller_deinit();
  esp_wifi_stop();
  esp_wifi_deinit();
  esp_wifi_disconnect();

  hspi = new SPIClass(FSPI);
  vspi = new SPIClass(HSPI);
  hspi->begin(SCK1_PIN, MISO1_PIN, MOSI1_PIN, CSN1_PIN);
  vspi->begin(SCK2_PIN, MISO2_PIN, MOSI2_PIN, CSN2_PIN);

  initRadio(radio1, hspi, "Radio 1");
  initRadio(radio2, vspi, "Radio 2");

  radio1.startConstCarrier(RF24_PA_MAX, ch);
  radio2.startConstCarrier(RF24_PA_MAX, ch);
}

void loop() {
  one(radio1);
  one(radio2);
}

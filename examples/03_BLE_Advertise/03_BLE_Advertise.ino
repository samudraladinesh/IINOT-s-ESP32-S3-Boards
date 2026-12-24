// 03_BLE_Advertise — advertises as "IINOT-ESP32S3-TEST" with one
// read/write characteristic. See docs/testing.md section 4.
//
// Pass: visible in a BLE scanner app (e.g. nRF Connect) within 5 seconds;
// a value written to the characteristic reads back correctly.

#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
#include <IINOT_BoardGuard.h>

#define SERVICE_UUID        "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define CHARACTERISTIC_UUID "beb5483e-36e1-4688-b7f5-ea07361b26a8"

BLECharacteristic *pCharacteristic;

void setup() {
  Serial.begin(115200);
  delay(1000);
  IINOT_printBoardBanner();
  Serial.println("\n=== BLE ADVERTISE + GATT TEST ===");

  BLEDevice::init("IINOT-ESP32S3-TEST");
  BLEServer *pServer = BLEDevice::createServer();
  BLEService *pService = pServer->createService(SERVICE_UUID);

  pCharacteristic = pService->createCharacteristic(
      CHARACTERISTIC_UUID,
      BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE);
  pCharacteristic->addDescriptor(new BLE2902());
  pCharacteristic->setValue("hello");

  pService->start();
  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->start();

  Serial.println("Advertising. Connect with a BLE scanner app.");
}

void loop() {
  delay(1000);
}

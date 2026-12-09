#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>

void setup() {
  Serial.begin(115200);
  Serial.println("Starting BLE...");

  // Initialize BLE
  BLEDevice::init("Dhamo-ESP32$");   
  BLEServer *pServer = BLEDevice::createServer();

  Serial.println("BLE device is now advertising!");
  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->start();
}

void loop() {
  delay(2000);
  Serial.println("Advertising...");
}
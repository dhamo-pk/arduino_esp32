#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

// UUIDs for service and characteristic
#define SERVICE_UUID        "180F"              // Standard Battery Service
#define CHAR_BATTERY_UUID   "2A19"              // Battery Level characteristic

BLEServer* pServer = nullptr;
BLEService* pService = nullptr;
BLECharacteristic* batteryChar = nullptr;

void setup() {
  Serial.begin(115200);
  Serial.println("Starting BLE with Battery Service...");

  BLEDevice::init("Dhamo-ESP32");  // Device name
  pServer = BLEDevice::createServer();

  pService = pServer->createService(SERVICE_UUID);

  // Create Battery Level characteristic
  batteryChar = pService->createCharacteristic(
    CHAR_BATTERY_UUID,
    BLECharacteristic::PROPERTY_READ |
    BLECharacteristic::PROPERTY_NOTIFY
  );

  batteryChar->setValue("75");   // initial battery %
  batteryChar->addDescriptor(new BLE2902());

  pService->start();

  // Start advertising
  BLEAdvertising* pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->start();

  Serial.println("BLE advertising started with Battery Service!");
}

void loop() {
  // Optional: simulate battery drain
  delay(5000);
  int battery = random(50, 100);          // random battery value for demo
  batteryChar->setValue(battery);
  batteryChar->notify();                  // notify connected clients
  Serial.print("Battery Level updated: "); Serial.println(battery);
}

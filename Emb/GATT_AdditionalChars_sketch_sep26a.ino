#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>

// UUIDs (generate your own at https://www.uuidgenerator.net/)
#define SERVICE_UUID           "12345678-1234-1234-1234-1234567890ab"
#define CHAR_UUID_VOLUME       "12345678-1234-1234-1234-1234567890ac"
#define CHAR_UUID_PRODUCTNAME  "12345678-1234-1234-1234-1234567890ad"
#define CHAR_UUID_SECRETMSG    "12345678-1234-1234-1234-1234567890ae"

BLECharacteristic *pVolumeCharacteristic;
BLECharacteristic *pProductNameCharacteristic;
BLECharacteristic *pSecretMsgCharacteristic;

// Callback class to handle writes
class MyCallbacks: public BLECharacteristicCallbacks {
    void onWrite(BLECharacteristic *pCharacteristic) override {
        String value = pCharacteristic->getValue(); // Arduino String
        if (value.length() > 0) {
            Serial.print("Characteristic Written: ");
            Serial.println(value);

            if (pCharacteristic == pVolumeCharacteristic) {
                Serial.print("New Volume: ");
                Serial.println(value);
            } 
            else if (pCharacteristic == pSecretMsgCharacteristic) {
                Serial.print("SecretMsg received: ");
                Serial.println(value);
            }
        }
    }
};

void setup() {
    Serial.begin(115200);
    Serial.println("Starting BLE server...");

    BLEDevice::init("Dhamo-ESP32");

    // Create server
    BLEServer *pServer = BLEDevice::createServer();

    // Create service
    BLEService *pService = pServer->createService(SERVICE_UUID);

    // Volume characteristic (read + write)
    pVolumeCharacteristic = pService->createCharacteristic(
                              CHAR_UUID_VOLUME,
                              BLECharacteristic::PROPERTY_READ |
                              BLECharacteristic::PROPERTY_WRITE
                            );
    pVolumeCharacteristic->setValue("5"); // Default volume
    pVolumeCharacteristic->setCallbacks(new MyCallbacks());

    // ProductName characteristic (read-only)
    pProductNameCharacteristic = pService->createCharacteristic(
                                    CHAR_UUID_PRODUCTNAME,
                                    BLECharacteristic::PROPERTY_READ
                                  );
    pProductNameCharacteristic->setValue("ESP32-AudioDevice");

    // SecretMsg characteristic (write-only)
    pSecretMsgCharacteristic = pService->createCharacteristic(
                                 CHAR_UUID_SECRETMSG,
                                 BLECharacteristic::PROPERTY_WRITE
                               );
    pSecretMsgCharacteristic->setCallbacks(new MyCallbacks());

    // Start service
    pService->start();

    // Start advertising
    BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
    pAdvertising->addServiceUUID(SERVICE_UUID);
    pAdvertising->setScanResponse(true);
    pAdvertising->setMinPreferred(0x06);  
    pAdvertising->setMinPreferred(0x12);
    BLEDevice::startAdvertising();

    Serial.println("BLE service started. Waiting for clients...");
}

void loop() {
    // Nothing needed in loop; BLE callbacks handle interactions
}

# ESP32 + Appium: Bluetooth LE test automation on real hardware

Can you test a Bluetooth device's mobile app end to end, without the real product? This experiment turns a cheap **ESP32 board** into a Bluetooth LE (BLE) peripheral that behaves like a small audio device, then drives a real Android phone with **Appium** to find it, connect to it and check the connection.

It touches both sides of connected-device testing: embedded firmware (Arduino, serial logs) and mobile automation (Appium, ADB, TestNG).

## How it works

```
ESP32 board (Arduino sketch)            Android phone                     Your computer
advertises "Dhamo-ESP32" over BLE  ->   nRF Connect app scans + connects  <-  Appium + TestNG drive the app
exposes GATT services and values        shows device and connection state      and assert the result
```

1. **Firmware** (`Emb/`): Arduino sketches make the ESP32 advertise over BLE and expose GATT services (the "menu" of values a BLE device offers).
2. **App under test:** Nordic's free [nRF Connect](https://www.nordicsemi.com/Products/Development-tools/nRF-Connect-for-mobile) app. Phones hide custom BLE devices in normal Bluetooth settings, but nRF Connect shows every advertising device.
3. **Tests** (`src/main/java/`): Appium opens nRF Connect, scans, finds the ESP32, taps Connect and asserts the state becomes `CONNECTED`.

## What's in the repo

| Path | What it is |
|---|---|
| `Emb/BLE_Advertise_sketch_sep25b.ino` | Simplest sketch: advertise as a BLE device |
| `Emb/GATT_sketch_sep25c.ino` | Standard Battery Service whose level changes every few seconds and notifies connected apps |
| `Emb/GATT_AdditionalChars_sketch_sep26a.ino` | Custom service with volume (read/write), product name (read) and a write-only message, like a small audio device |
| `src/main/java/io/github/dhamopk/Vanilla_android.java` | Android tests: scan for the device, then connect and check the state |
| `src/main/java/io/github/dhamopk/Vanilla_ios.java` | iOS version (work in progress) |
| `testng.xml` | Test suite definition |

## Run it yourself

**You need:** an ESP32 dev board, the Arduino IDE with ESP32 board support, an Android phone with USB debugging and nRF Connect installed, Java 11, Maven, and Appium 2 with the UiAutomator2 driver.

1. Open a sketch from `Emb/` in the Arduino IDE, flash it to the ESP32 and check the Serial Monitor (115200 baud) says it is advertising.
2. Connect the phone and find its ID with `adb devices`.
3. Start Appium: `appium`
4. Run the tests, passing your phone's ID:

   ```bash
   ANDROID_DEVICE=<your-device-id> mvn test
   ```

## Lessons learned

- Phones filter BLE devices in their normal settings, so a scanner app like nRF Connect is the reliable way to see custom peripherals.
- Reset the board between runs: a stale connection leaves the app stuck at "discovering services" and the connect test fails.
- Simulating values on the board (like a draining battery) lets you reach app states, such as low-battery alerts, that are slow or awkward to reach on real hardware.

## Built with

ESP32 · Arduino · Bluetooth LE (GATT) · Appium 9 (Java client) · Selenium 4 · TestNG · Maven

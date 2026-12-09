package io.github.dhamopk;

import io.appium.java_client.android.AndroidDriver;
import io.appium.java_client.android.options.UiAutomator2Options;
import io.appium.java_client.remote.AutomationName;
import org.openqa.selenium.By;
import org.openqa.selenium.NoSuchElementException;
import org.openqa.selenium.WebElement;
import org.openqa.selenium.support.ui.FluentWait;
import org.openqa.selenium.support.ui.Wait;
import org.testng.Assert;
import org.testng.annotations.AfterTest;
import org.testng.annotations.BeforeTest;
import org.testng.annotations.Test;

import java.net.MalformedURLException;
import java.net.URL;
import java.time.Duration;
import java.util.List;

public class Vanilla_android {
    private static final String BLE_DEVICE_NAME = "Dhamo-ESP32";
    Wait<AndroidDriver> wait;
    private AndroidDriver driver;

    @BeforeTest
    public void setUpAndroid() throws MalformedURLException {
        UiAutomator2Options options = new UiAutomator2Options();
        options.setPlatformName("Android");
        options.setAutomationName(AutomationName.ANDROID_UIAUTOMATOR2);
        options.setDeviceName(System.getenv().getOrDefault("ANDROID_DEVICE", "emulator-5554"));
        options.setCapability("appPackage", "no.nordicsemi.android.mcp");
        options.setCapability("appActivity", "no.nordicsemi.android.mcp.MainActivity");
        options.setCapability("autoGrantPermissions", true);
        //options.setCapability("noReset", true);
        driver = new AndroidDriver(new URL("http://127.0.0.1:4723"), options);

        // Wait for BLE devices to appear
        wait = new FluentWait<>(driver)
                .withTimeout(Duration.ofSeconds(15))
                .pollingEvery(Duration.ofSeconds(1))
                .ignoring(NoSuchElementException.class);
    }

    @Test(priority = 0)
    public void scanBLEDeviceTest() {
        driver.navigate().back(); // To skip tutorials screens

        boolean isExpectedDeviceFound = false;

        List<WebElement> bleDevices = wait.until(d ->
                d.findElements(By.xpath("//android.widget.TextView[@resource-id='no.nordicsemi.android.mcp:id/display_name']"))
        );

        System.out.println("Found BLE devices: " + bleDevices.size());

        for (WebElement device : bleDevices) {
            String deviceName = device.getText();
            System.out.println("Device: " + deviceName);

            if (deviceName.contains(BLE_DEVICE_NAME)) {
                isExpectedDeviceFound = true;
                break;  // stop checking once found
            }
        }
        Assert.assertTrue(isExpectedDeviceFound, "Expected BLE device is NOT found.");
    }

    @Test(priority = 1)
    public void connectBLEDeviceTest() throws InterruptedException {

        WebElement targetDevice = wait.until(d ->
                d.findElement(By.xpath("//android.widget.TextView[@resource-id='no.nordicsemi.android.mcp:id/display_name' and @text='Dhamo-ESP32']/../(//android.widget.TextView[@text='CONNECT'])[1]"))
        );

        System.out.println("Connecting the device::" + BLE_DEVICE_NAME);
        targetDevice.click();

        WebElement connectionState = wait.until(d ->
                d.findElement(By.xpath("//android.widget.TextView[@resource-id='no.nordicsemi.android.mcp:id/connection_state']"))
        );

        Assert.assertEquals(connectionState.getText(), "CONNECTED", "Expected BLE device is NOT connected.");
    }

    @AfterTest(enabled = false)
    public void tearDownAndroid() {
        if (driver==null) {
            driver.quit();
        }
    }
}
# Gesture Media Controller

## Prototype usage:

1. Forget/Disconnect prototype from previous device if applicable
2. Set toggle on bottom of device to specific device OS (W = Windows/Mac?, A = Android/iOS)
3. Turn on prototype
4. Connect via bluetooth to device (shows up as Wave player)
5. Start playing media (not paused)
6. Set volume to 50% on device
7. Use the prototype as wanted


## Setup:

* Download and install Visual Studio Code
* Install the PlatformIO extension in VS Code 
* Clone this repo and open it from PlatformIO
* Build and Upload the project

You might need to install the drivers of the ESP32 if it doesnt show up in the device manager:
https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers

If you have issues with connecting the ESP32 check these links:
* https://docs.espressif.com/projects/esp-idf/en/latest/esp32/get-started/establish-serial-connection.html
* https://randomnerdtutorials.com/esp32-troubleshooting-guide/

If you are unsure about how PlatformIO works check out their quick start guide: https://docs.platformio.org/en/latest//integration/ide/vscode.html#quick-start
  
## Device & Components

**Development Platform:** Visual Studio Code + PlatformIO

**Microcontroller:** ESP32 (DOIT Devkit V1) 
![Pinout](https://www.mischianti.org/wp-content/uploads/2020/11/ESP32-DOIT-DEV-KIT-v1-pinout-mischianti.png)

**Gyro/Accelerometer:** MPU6050

**Ultrasonic Sensor:** HC-SR04

**Connection Diagram:** 

![Diagram](circuit_v01.JPG)

& optional switch between ground and D23

## Material

**Useful tutorials/links:**
* Ultrasonic: https://microcontrollerslab.com/hc-sr04-ultrasonic-esp32-tutorial/
* Gyroscope: https://randomnerdtutorials.com/esp32-mpu-6050-accelerometer-gyroscope-arduino/
* Gyroscope (Advanced): https://ulrichbuschbaum.wordpress.com/2015/01/18/using-the-mpu6050s-dlpf/
* PlatformIO: https://docs.platformio.org/en/latest/tutorials/espressif32/arduino_debugging_unit_testing.html

Potential Libraries:
* https://github.com/T-vK/ESP32-BLE-Keyboard
* https://github.com/ErickSimoes/Ultrasonic?utm_source=platformio&utm_medium=piohome
# Software Installation

## CH340 Driver Installation
Connect the ESP8266 to your computer, visit <https://www.wch-ic.com/downloads/category/67.html>, and download and install the CH340 driver.
<img src="../assets/ch340_driver_list.png" alt="CH340 Driver List" width="35%">

## Arduino IDE Installation
Go to <https://github.com/arduino/arduino-ide/releases>, find the latest version, and download and install it.

## Arduino IDE Configuration
Open Arduino IDE, click **File** -> **Preferences**, and enter the following in **"Additional boards manager URLs"**:
`https://arduino.esp8266.com/stable/package_esp8266com_index.json`

<img src="../assets/ide_configuration.png" alt="IDE Configuration" width="35%">

Next, install the ESP8266 SDK for Arduino IDE. Click **Boards Manager**, search for **esp8266**, and install it.

<img src="../assets/install_SDK.png" alt="Install SDK" width="35%">

> **Note: If you are in mainland China, the installation may be extremely slow. Please visit https://arduino.me/a/esp8266 and use the offline installation package instead.**

Finally, install the libraries required by this project. Click **Library Manager**, search for the following libraries, and install them.
| Library | Author | Purpose |
|---------|--------|---------|
| TBPubSubClient | ThingsBoard | MQTT communication |
| Sensirion I2C SCD4x | Sensirion | SCD41 CO₂ sensor |
| PMS Library | Mariusz Kacki | PMS5003 particle sensor |
| BH1750 | Christopher Laws | BH1750 light sensor |
| Adafruit AHTX0 | Adafruit | AHT20 temperature & humidity sensor |
| Adafruit BMP280 Library | Adafruit | BMP280 pressure sensor |

> **Note: If a window similar to the image below appears, click "INSTALL ALL"**

<img src="../assets/install_dependencies.png" alt="Install SDK" width="35%">
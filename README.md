# Environmental Monitor
Environmental Monitor is an ESP8266-based project that uses multiple sensors, including AHT20, BMP280, PMS5003, SCD41, and BH1750, to monitor temperature and humidity, air pressure, PM1.0, PM2.5, PM10, carbon dioxide, and light intensity in real time. The ESP8266 uploads this data to ThingsBoard via the MQTT protocol, so users can check the data on the ThingsBoard dashboard anytime.
<div align="center">
  <img src="assets/project_screenshot_1.png" alt="Project Screenshot 1" width="35%">
</div>

## How to Use
Please refer to the documentation:
- [1. Hardware Setup](docs/01-hardware-setup.md)
- [2. Software Installation](docs/02-software-installation.md)
- [3. ThingsBoard Configuration](docs/03-thingsboard-config.md)
- [4. Conpile the Program](docs/04-compile-the-program.md)


## Dependencies

### External Libraries (install via Arduino Library Manager)

| Library | Author | Purpose |
|---------|--------|---------|
| TBPubSubClient | ThingsBoard | MQTT communication |
| Sensirion I2C SCD4x | Sensirion | SCD41 CO₂ sensor |
| PMS Library | Mariusz Kacki | PMS5003 particle sensor |
| BH1750 | Christopher Laws | BH1750 light sensor |
| Adafruit AHTX0 | Adafruit | AHT20 temperature & humidity sensor |
| Adafruit BMP280 Library | Adafruit | BMP280 pressure sensor |

### Built-in Libraries (included with ESP8266 board package)

| Library | Purpose |
|---------|---------|
| ESP8266WiFi | Wi-Fi connectivity |
| Wire | I²C communication |
| SoftwareSerial | Software serial for PMS5003 |

## License
This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
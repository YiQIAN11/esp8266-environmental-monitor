# Hardware Setup

## Required Components

| Component | Quantity |
|-----------|----------|
| ESP8266 NodeMCU (CH340) | 1 | 
| SCD41 CO₂ sensor | 1 |
| PMS5003 particle sensor | 1 |
| BH1750 light sensor | 1 |
| AHT20 temperature & humidity sensor | 1 | 
| BMP280 pressure sensor | 1 | 
| Breadboard | 1 |
| Jumper wires (male-to-male & male-to-female) | As needed |
| Type-C to USB cable | 1 |
## Pin Connections

### I²C Sensors
All I²C sensors share the same SDA and SCL lines:

| Sensor | VCC | GND | SDA | SCL |
|--------|-----|-----|-----|-----|
| SCD41 | 3.3V | GND | D2 (GPIO4) | D1 (GPIO5) |
| BH1750 | 3.3V | GND | D2 (GPIO4) | D1 (GPIO5) |
| AHT20 | 3.3V | GND | D2 (GPIO4) | D1 (GPIO5) |
| BMP280 | 3.3V | GND | D2 (GPIO4) | D1 (GPIO5) |

> **Note: BH1750's ADDR pin connects to GND**


### PMS5003 (UART)

| PMS5003 Pin | Connection |
|-------------|-------------|
| VCC (Pin 1) | 5V (Vin or VU on NodeMCU) |
| GND (Pin 2) | GND |
| TX (Pin 4) | D5 (GPIO14) |
| RX (Pin 5) | Not connected (optional) |

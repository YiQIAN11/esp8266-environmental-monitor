/*
 * Copyright (c) 2026 Yi Qian
 *
 * This project is licensed under the MIT License.
 * See the LICENSE file in the project root for full license text.
 *
 * Multi-Sensor Environmental Monitor
 * Sends data to ThingsBoard every 30 seconds via MQTT.
 *
 * Hardware:  ESP8266 NodeMCU
 * Sensors:   SCD41 (CO2), PMS5003 (PM), BH1750 (Light),
 *            AHT20 (Temp/Hum), BMP280 (Pressure)
 *
 * Dependencies
 * 
 * External Libraries (install via Arduino Library Manager):
 *   - TBPubSubClient by ThingsBoard for MQTT communication
 *   - Sensirion I2C SCD4x by Sensirion for SCD41 CO2 sensor
 *   - PMS Library by Mariusz Kacki for PMS5003 particle sensor
 *   - BH1750 by Christopher Laws for BH1750 light sensor
 *   - Adafruit AHTX0 by Adafruit for AHT20 temperature & humidity sensor
 *   - Adafruit BMP280 Library by Adafruit for BMP280 pressure sensor
 * 
 * Built-in Libraries (included with ESP8266 board package):
 *   - ESP8266WiFi for Wi-Fi connectivity
 *   - Wire for I2C communication
 *   - SoftwareSerial for PMS5003 software serial
 */

#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include <Wire.h>
#include <SoftwareSerial.h>
#include <SensirionI2cScd4x.h>
#include <PMS.h>
#include <BH1750.h>
#include <Adafruit_AHTX0.h>
#include <Adafruit_BMP280.h>

// ========== Configuration ==========
const char* WIFI_SSID = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const char* THINGSBOARD_SERVER = "mqtt.thingsboard.cloud";
const int   THINGSBOARD_PORT   = 1883;
const char* TOKEN              = "YOUR_TOKEN";

// ========== Pin & I2C Addresses ==========
#define PMS_RX D5
#define SCD4X_I2C_ADDR 0x62

// ========== Sensor Objects ==========
SensirionI2cScd4x scd4x;
SoftwareSerial pmsSerial(PMS_RX, -1);
PMS pms(pmsSerial);
PMS::DATA pmsData;
BH1750 lightMeter(0x23);      // I2C address 0x23 (default)
Adafruit_AHTX0 aht;
Adafruit_BMP280 bmp;

WiFiClient espClient;
PubSubClient mqtt(espClient);

// ========== Data Storage ==========
uint16_t co2Value = 0;            bool co2Valid = false;
uint16_t pm1_0 = 0, pm2_5 = 0, pm10_0 = 0; bool pmValid = false;
float    luxValue = 0;           bool luxValid = false;
float    tempAHT = 0, humAHT = 0; bool ahtValid = false;
float    pressure = 0;            bool bmpValid = false;

uint8_t co2FailCount = 0;        // Consecutive SCD41 read failures
const unsigned long INTERVAL = 30000;   // 30 seconds
unsigned long lastTime = 0;

// ========== Function Prototypes ==========
void connectWiFi();
void reconnectMQTT();
void readSensorsAndUpload();

// ========== Setup ==========
void setup() {
  Serial.begin(115200);
  Wire.begin(D2, D1);
  Wire.setClock(100000);         // Reliable I2C speed

  // SCD41: start periodic measurement (~5 s interval)
  scd4x.begin(Wire, SCD4X_I2C_ADDR);
  scd4x.stopPeriodicMeasurement();
  delay(100);
  if (scd4x.startPeriodicMeasurement()) {
    Serial.println("SCD41 start failed");
  } else {
    Serial.println("SCD41 periodic measurement started");
    delay(1500);                 // Allow first reading to become ready
  }

  // PMS5003
  pmsSerial.begin(9600);
  Serial.println("PMS5003 ready");

  // BH1750 (one‑shot high‑resolution to avoid I2C contention)
  if (lightMeter.begin(BH1750::ONE_TIME_HIGH_RES_MODE)) {
    Serial.println("BH1750 (one-shot) ready");
  } else {
    Serial.println("BH1750 init failed");
  }

  // AHT20
  if (aht.begin()) {
    Serial.println("AHT20 ready");
  } else {
    Serial.println("AHT20 failed");
  }

  // BMP280 (try both common addresses)
  if (bmp.begin(0x76) || bmp.begin(0x77)) {
    Serial.println("BMP280 ready");
  } else {
    Serial.println("BMP280 failed");
  }

  connectWiFi();
  mqtt.setServer(THINGSBOARD_SERVER, THINGSBOARD_PORT);
}

// ========== Main Loop ==========
void loop() {
  if (!mqtt.connected()) {
    reconnectMQTT();
  }
  mqtt.loop();

  if (millis() - lastTime >= INTERVAL) {
    readSensorsAndUpload();
    lastTime = millis();
  }
}

// ========== WiFi Connection ==========
void connectWiFi() {
  Serial.print("Connecting to WiFi ");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected, IP: " + WiFi.localIP().toString());
}

// ========== MQTT Reconnect ==========
void reconnectMQTT() {
  while (!mqtt.connected()) {
    Serial.print("Connecting to ThingsBoard MQTT...");
    if (mqtt.connect("ESP8266_NodeMCU", TOKEN, NULL)) {
      Serial.println("success");
    } else {
      Serial.print("failed, rc=");
      Serial.print(mqtt.state());
      Serial.println(" retrying in 5 s...");
      delay(5000);
    }
  }
}

// ========== Sensor Reading & Upload ==========
void readSensorsAndUpload() {
  // --- SCD41 (highest priority to avoid I2C conflicts) ---
  bool dataReady = false;
  int16_t error = scd4x.getDataReadyStatus(dataReady);
  if (error == 0 && dataReady) {
    uint16_t co2;
    float t, h;
    delay(1);
    error = scd4x.readMeasurement(co2, t, h);
    if (error == 0) {
      co2Value = co2;
      co2Valid = true;
      co2FailCount = 0;
      Serial.printf("CO2 read success: %d ppm\n", co2Value);
    } else {
      co2Valid = false;
      co2FailCount++;
      Serial.printf("SCD41 readMeasurement error: %d\n", error);
    }
  } else {
    co2Valid = false;
    co2FailCount++;
    if (error != 0)
      Serial.printf("SCD41 getDataReady error: %d\n", error);
    else
      Serial.println("SCD41 data not ready");
  }

  // Restart periodic measurement if SCD41 fails twice in a row
  if (co2FailCount >= 2) {
    Serial.println("SCD41 fault – restarting periodic measurement...");
    scd4x.stopPeriodicMeasurement();
    delay(100);
    scd4x.startPeriodicMeasurement();
    delay(1500);
    co2FailCount = 0;
  }

  // --- AHT20 ---
  sensors_event_t humidity, temperature;
  if (aht.getEvent(&humidity, &temperature)) {
    tempAHT = temperature.temperature;
    humAHT  = humidity.relative_humidity;
    ahtValid = true;
  } else {
    ahtValid = false;
  }

  // --- BH1750 (one-shot) ---
  lightMeter.configure(BH1750::ONE_TIME_HIGH_RES_MODE);
  delay(180);  // conversion time for high-resolution mode
  float lux = lightMeter.readLightLevel();
  if (lux >= 0) {
    luxValue = lux;
    luxValid = true;
  } else {
    luxValid = false;
  }

  // --- BMP280 (pressure only) ---
  float press = bmp.readPressure() / 100.0F;
  if (!isnan(press)) {
    pressure = press;
    bmpValid = true;
  } else {
    bmpValid = false;
  }

  // --- PMS5003 (software serial, independent of I2C bus) ---
  if (pms.readUntil(pmsData, 200)) {
    pm1_0 = pmsData.PM_AE_UG_1_0;
    pm2_5 = pmsData.PM_AE_UG_2_5;
    pm10_0 = pmsData.PM_AE_UG_10_0;
    pmValid = true;
  } else {
    pmValid = false;
  }

  // --- Print readings ---
  Serial.println("--- Sensor Readings ---");
  if (co2Valid) Serial.printf("CO2: %d ppm\n", co2Value);
  if (pmValid)  Serial.printf("PM1.0: %d, PM2.5: %d, PM10: %d µg/m³\n", pm1_0, pm2_5, pm10_0);
  if (luxValid) Serial.printf("Light: %.1f lx\n", luxValue);
  if (ahtValid) Serial.printf("AHT20 Temp: %.1f°C, Hum: %.1f%%\n", tempAHT, humAHT);
  if (bmpValid) Serial.printf("Pressure: %.1f hPa\n", pressure);

  // --- Build JSON payload ---
  String payload = "{";
  bool first = true;

  if (co2Valid) {
    payload += "\"co2\":" + String(co2Value);
    first = false;
  }
  if (pmValid) {
    if (!first) payload += ",";
    payload += "\"pm1_0\":" + String(pm1_0);
    payload += ",\"pm2_5\":" + String(pm2_5);
    payload += ",\"pm10\":"  + String(pm10_0);
    first = false;
  }
  if (luxValid) {
    if (!first) payload += ",";
    payload += "\"light\":" + String(luxValue, 1);
    first = false;
  }
  if (ahtValid) {
    if (!first) payload += ",";
    payload += "\"temperature_aht\":" + String(tempAHT, 1);
    payload += ",\"humidity_aht\":"    + String(humAHT, 1);
    first = false;
  }
  if (bmpValid) {
    if (!first) payload += ",";
    payload += "\"pressure\":" + String(pressure, 1);
    first = false;
  }

  payload += "}";

  if (first) {
    Serial.println("No valid data, skipping upload");
    return;
  }

  // --- Publish to ThingsBoard ---
  if (mqtt.publish("v1/devices/me/telemetry", payload.c_str())) {
    Serial.println("Upload success: " + payload);
  } else {
    Serial.println("Upload failed!");
  }
}
#pragma once
#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <DHT.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <time.h>
#include <BH1750.h>

// ---------- Wi-Fi ----------

const char* WifiName = "Pixel_9973";
const char* WifiPassword = "00000000";
const char* Timezone = "EET-2EEST,M3.5.0/3,M10.5.0/4"; // Bulgaria time zone

// ---------- Pins ----------

constexpr int DhtPin = 4;
constexpr int DhtType = DHT22;

constexpr int OledSda = 26;
constexpr int OledScl = 27;

constexpr int SoilMoisturePin = 34;

constexpr int SdCsPin = 5;
constexpr int SdSckPin = 18;
constexpr int SdMisoPin = 19;
constexpr int SdMosiPin = 23;

constexpr int Relay1Pin = 32;
constexpr int Relay2Pin = 33;

// ---------- Display ----------

constexpr int ScreenWidth = 128;
constexpr int ScreenHeight = 64;

WebServer server(80);

DHT dht(DhtPin, DhtType);

Adafruit_SSD1306 display(ScreenWidth, ScreenHeight, &Wire, -1);

BH1750 lightMeter;

// ---------- State ----------

float lastTemperatureC = NAN;
float lastHumidity = NAN;
float lastLightLux = NAN;
int lastSoilMoistureRaw = -1;
float lastSoilMoisturePercent = NAN;
float lastLightPercent = NAN;

bool lightOk = false;
bool sdOk = false;
bool wifiOk = false;
bool timeOk = false;

constexpr bool RelayActiveLow = true;
bool relay1On = false;
bool relay2On = false;

unsigned long lastDhtReadMs = 0;
unsigned long lastLightReadMs = 0;
unsigned long lastSoilReadMs = 0;
unsigned long lastLogMs = 0;
unsigned long lastDisplayUpdateMs = 0;

constexpr int SoilDryValue = 3000;
constexpr int SoilWetValue = 150;
constexpr float LightDarkValue = 0.0f;
constexpr float LightBrightValue = 5000.0f;
//constexpr float LightBrightValue = 55000.0f;

constexpr unsigned long SensorReadIntervalMs = 2000;
constexpr unsigned long LogIntervalMs = 60000;
constexpr unsigned long DisplayUpdateIntervalMs = 2000;

constexpr float SoilTurnOnPercent = 10.0f;
constexpr float SoilTurnOffPercent = 50.0f;

constexpr float LightTurnOnPercent = 1.0f;
constexpr float LightTurnOffPercent = 10.0f;

const char* LogFileName = "/log.csv";
constexpr uint32_t SdSpiSpeedHz = 1000000;

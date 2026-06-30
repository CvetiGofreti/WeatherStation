#include "config.h"
#include "timeSync.h"
#include "webPage.h"
#include "sensors.h"
#include "displayScreen.h"
#include "SDStorage.h"
#include "webServerCommunication.h"
#include "control.h"

void setup()
{
  Serial.begin(115200);
  delay(1000);

  Serial.println("Starting Plant Monitor...");

  dht.begin();

  Wire.begin(OledSda, OledScl);
  lightOk = lightMeter.begin(BH1750::CONTINUOUS_HIGH_RES_MODE);

  if (lightOk)
  {
    Serial.println("BH1750 light sensor OK");
  }
  else
  {
    Serial.println("BH1750 light sensor not found");
  }

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C))
  {
    Serial.println("OLED not found");
    while (true)
    {
      delay(1000);
    }
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Starting...");
  display.display();

  setupSdCard();
  setupControl();

  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("Connecting WiFi...");
  display.display();

  WiFi.mode(WIFI_STA);
  WiFi.begin(WifiName, WifiPassword);

  Serial.print("Connecting to WiFi: ");
  Serial.println(WifiName);

  unsigned long wifiStart = millis();

  while (WiFi.status() != WL_CONNECTED && millis() - wifiStart < 30000)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println();

  if (WiFi.status() == WL_CONNECTED)
  {
    wifiOk = true;

    Serial.print("WiFi connected. Open: http://");
    Serial.println(WiFi.localIP());

    initNetworkTime();
    setupWebServer();
  }
  else
  {
    wifiOk = false;
    timeOk = false;

    Serial.print("WiFi failed. Status code: ");
    Serial.println(WiFi.status());
    Serial.println("Logging still works, but timestamp will be N/A.");
  }
}

void loop()
{
  if (wifiOk)
  {
    server.handleClient();
  }

  readDHTSensor();
  readLightSensor();
  readSoilMoistureSensor();
  logToSdCard();
  updateDisplay();
  updateControls();
}
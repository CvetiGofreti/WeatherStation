#pragma once
#include "config.h"

void drawBox(int x, int y, int w, int h)
{
  display.drawRoundRect(x, y, w, h, 3, SSD1306_WHITE);
}

void updateDisplay()
{
  unsigned long now = millis();

  if (now - lastDisplayUpdateMs < DisplayUpdateIntervalMs)
  {
    return;
  }

  lastDisplayUpdateMs = now;

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);

  display.setCursor(4, 0);
  display.print(getDateTimeString());

  display.setCursor(4, 8);
  if (wifiOk)
  {
    display.print(WiFi.localIP());
  }
  else
  {
    display.print("No WiFi");
  }

  display.setCursor(98, 8);
  display.print(sdOk ? "SD" : "--");

  display.drawLine(0, 16, 127, 16, SSD1306_WHITE);

  if (isnan(lastTemperatureC) || isnan(lastHumidity))
  {
    drawBox(8, 24, 112, 32);
    display.setTextSize(2);
    display.setCursor(22, 33);
    display.print("DHT ERR");
    display.display();
    return;
  }

  drawBox(2, 19, 61, 24);
  display.setTextSize(1);
  display.setCursor(7, 23);
  display.print("TEMP");

  display.setTextSize(1);
  display.setCursor(7, 34);
  display.print(lastTemperatureC, 1);
  display.print(" C");

  drawBox(65, 19, 61, 24);
  display.setTextSize(1);
  display.setCursor(70, 23);
  display.print("HUM");

  display.setCursor(70, 34);
  display.print(lastHumidity, 1);
  display.print("%");

  drawBox(2, 45, 124, 18);
  display.setTextSize(1);
  display.setCursor(7, 50);

  display.print("L:");

  if (!isnan(lastLightPercent))
  {
    display.print(lastLightPercent, 0);
    display.print("%");
  }
  else
  {
    display.print("N/A");
  }

  display.print(", ");

  if (!isnan(lastLightLux))
  {
    display.print(lastLightLux, 0);
  }
  else
  {
    display.print("N/A");
  }

  display.print(" S:");
  if (!isnan(lastSoilMoisturePercent))
  {
    display.print(lastSoilMoisturePercent, 0);
    display.print("%");
  }
  else
  {
    display.print("N/A");
  }

  display.print(", ");

  if (lastSoilMoistureRaw >= 0)
  {
    display.print(lastSoilMoistureRaw);
  }
  else
  {
    display.print("N/A");
  }

  display.display();
}

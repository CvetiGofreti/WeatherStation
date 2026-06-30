#pragma once

#include "config.h"
#include "timeSync.h"

void setupSdCard()
{
  SPI.begin(SdSckPin, SdMisoPin, SdMosiPin, SdCsPin);

  if (!SD.begin(SdCsPin, SPI, SdSpiSpeedHz))
  {
    Serial.println("SD card failed or not present");
    sdOk = false;
    return;
  }

  sdOk = true;
  Serial.println("SD card initialized");

  if (!SD.exists(LogFileName))
  {
    File file = SD.open(LogFileName, FILE_WRITE);

    if (file)
    {
      file.println("datetime,temperature_c,humidity_percent,light_percent,soil_moisture_percent");
      file.close();
      Serial.println("Created /log.csv");
    }
    else
    {
      Serial.println("Failed to create /log.csv");
      sdOk = false;
    }
  }
}

void logToSdCard()
{
  if (!sdOk)
  {
    return;
  }

  if (isnan(lastTemperatureC) || isnan(lastHumidity))
  {
    return;
  }

  unsigned long now = millis();

  if (now - lastLogMs < LogIntervalMs)
  {
    return;
  }

  lastLogMs = now;

  File file = SD.open(LogFileName, FILE_APPEND);

  if (!file)
  {
    Serial.println("Failed to open /log.csv");
    sdOk = false;
    return;
  }

  file.print(getDateTimeString());
  file.print(",");

  file.print(lastTemperatureC, 2);
  file.print(",");

  file.print(lastHumidity, 2);
  file.print(",");

  if (!isnan(lastLightPercent))
  {
    file.print(lastLightPercent, 1);
  }
  else
  {
    file.print("N/A");
  }

  file.print(",");

  if (!isnan(lastSoilMoisturePercent))
  {
    file.println(lastSoilMoisturePercent, 1);
  }
  else
  {
    file.println("N/A");
  }

  file.close();

  Serial.println("Saved line to SD card");
}
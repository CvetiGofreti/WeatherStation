#pragma once
#include "config.h"

void readSoilMoistureSensor()
{
  unsigned long now = millis();

  if (now - lastSoilReadMs < SensorReadIntervalMs)
  {
    return;
  }

  lastSoilReadMs = now;

  lastSoilMoistureRaw = analogRead(SoilMoisturePin);
  lastSoilMoisturePercent = 100.0f * (SoilDryValue - lastSoilMoistureRaw) / (SoilDryValue - SoilWetValue);
  lastSoilMoisturePercent = constrain(lastSoilMoisturePercent, 0.0f, 100.0f);

  Serial.print("Soil moisture: ");
  Serial.print(lastSoilMoisturePercent, 1);
  Serial.println(" %");
}

void readLightSensor()
{
  unsigned long now = millis();

  if (now - lastLightReadMs < SensorReadIntervalMs)
  {
    return;
  }

  lastLightReadMs = now;

  if (!lightOk)
  {
    return;
  }

  lastLightLux = lightMeter.readLightLevel();

  if (lastLightLux < 0.0f)
  {
    return;
  }

  lastLightPercent = 100.0f * (lastLightLux - LightDarkValue) / (LightBrightValue - LightDarkValue);

  lastLightPercent = constrain(lastLightPercent, 0.0f, 100.0f);

  Serial.print("Light: ");
  Serial.print(lastLightPercent, 1);
  Serial.println(" %");
}

void readDHTSensor()
{
  unsigned long now = millis();

  if (now - lastDhtReadMs < SensorReadIntervalMs)
  {
    return;
  }

  lastDhtReadMs = now;

  float humidity = dht.readHumidity();
  float temperatureC = dht.readTemperature();

  if (!isnan(humidity) && !isnan(temperatureC))
  {
    lastHumidity = humidity;
    lastTemperatureC = temperatureC;

    Serial.print("Temperature: ");
    Serial.print(lastTemperatureC, 2);
    Serial.print(" C, Humidity: ");
    Serial.print(lastHumidity, 2);
    Serial.println(" %");
  }
  else
  {
    Serial.println("DHT read failed");
  }
}

#pragma once
#include "config.h"

String getDateTimeString() 
{
  struct tm timeInfo;

  if (!getLocalTime(&timeInfo)) 
  {
    return "N/A";
  }

  char buffer[32];

  strftime(buffer, sizeof(buffer), "%d/%m %H:%M", &timeInfo);

  return String(buffer);
}

void initNetworkTime() 
{
  if (!wifiOk) 
  {
    timeOk = false;
    return;
  }

  configTzTime(Timezone, "pool.ntp.org", "time.nist.gov");

  Serial.print("Syncing time");

  struct tm timeInfo;
  unsigned long startMs = millis();
  constexpr unsigned long networkTimeInitTimeout = 15000;

  while (!getLocalTime(&timeInfo) && millis() - startMs < networkTimeInitTimeout)
  {
    Serial.print(".");
    delay(500);
  }

  Serial.println();

  if (getLocalTime(&timeInfo))
  {
    timeOk = true;
    Serial.print("Time synced: ");
    Serial.println(getDateTimeString());
  }
  else
  {
    timeOk = false;
    Serial.println("Time sync failed. CSV will use N/A.");
  }
}

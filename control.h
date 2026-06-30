#pragma once
#include "config.h"

void setRelayOutput(int pin, bool on)
{
  if (RelayActiveLow)
  {
    digitalWrite(pin, on ? LOW : HIGH);
  }
  else
  {
    digitalWrite(pin, on ? HIGH : LOW);
  }
}

void setRelay1(bool on)
{
  if (relay1On == on)
  {
    return;
  }

  relay1On = on;
  setRelayOutput(Relay1Pin, on);

  Serial.print("Relay 1 soil control: ");
  Serial.println(on ? "ON" : "OFF");
}

void setRelay2(bool on)
{
  if (relay2On == on)
  {
    return;
  }

  relay2On = on;
  setRelayOutput(Relay2Pin, on);

  Serial.print("Relay 2 light control: ");
  Serial.println(on ? "ON" : "OFF");
}

void setupControl()
{
  pinMode(Relay1Pin, OUTPUT);
  pinMode(Relay2Pin, OUTPUT);

  relay1On = false;
  relay2On = false;

  setRelayOutput(Relay1Pin, false);
  setRelayOutput(Relay2Pin, false);
}

void updateSoilControl()
{
  if (isnan(lastSoilMoisturePercent))
  {
    return;
  }

  if (!relay1On && lastSoilMoisturePercent <= SoilTurnOnPercent)
  {
    setRelay1(true);
  }
  else if (relay1On && lastSoilMoisturePercent >= SoilTurnOffPercent)
  {
    setRelay1(false);
  }
}

void updateLightControl()
{
  if (isnan(lastLightPercent))
  {
    return;
  }

  if (!relay2On && lastLightPercent <= LightTurnOnPercent)
  {
    setRelay2(true);
  }
  else if (relay2On && lastLightPercent >= LightTurnOffPercent)
  {
    setRelay2(false);
  }
}

void updateControls()
{
  updateSoilControl();
  updateLightControl();
}
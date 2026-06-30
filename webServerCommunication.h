#pragma once
#include "config.h"
#include "webPage.h"
#include "timeSync.h"

void handleRoot()
{
  server.send_P(200, "text/html", WebPage);
}

void handleLogCsv()
{
  if (!sdOk)
  {
    server.send(500, "text/plain", "SD card not available");
    return;
  }

  File file = SD.open(LogFileName, FILE_READ);

  if (!file)
  {
    server.send(404, "text/plain", "log.csv not found");
    return;
  }

  server.streamFile(file, "text/csv");
  file.close();
}

void setupWebServer()
{
  server.on("/", handleRoot);
  server.on("/log.csv", handleLogCsv);
  server.begin();

  Serial.println("Web server started");
}

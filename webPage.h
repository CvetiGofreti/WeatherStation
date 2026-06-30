#pragma once

const char WebPage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset="UTF-8">
  <title>Weather Station</title>

  <style>
    body 
    {
      font-family: Arial;
      margin: 20px;
    }

    button, select 
    {
      padding: 6px;
      margin: 5px;
    }

    canvas 
    {
      border: 1px solid #aaa;
      width: 100%;
      max-width: 1000px;
      height: 400px;
    }
  </style>
</head>

<body>
  <h1>Weather Station</h1>

  <button onclick="downloadLog()">Download log file</button>

  <label>Day:</label>
  <select id="daySelect" onchange="drawSelectedGraph()"></select>

  <label>Value:</label>
  <select id="valueSelect" onchange="drawSelectedGraph()">
    <option value="temperature">Temperature</option>
    <option value="humidity">Humidity</option>
    <option value="light">Light</option>
    <option value="soil">Soil moisture</option>
  </select>

  <br><br>

  <canvas id="chart" width="1000" height="400"></canvas>

  <script>
    let rows = [];

    const values = 
    {
      temperature: { label: "Temperature", unit: "C" },
      humidity: { label: "Humidity", unit: "%" },
      light: { label: "Light", unit: "%" },
      soil: { label: "Soil moisture", unit: "%" }
    };

    function downloadLog() 
    {
      window.location.href = "/log.csv";
    }

    async function loadCsv() 
    {
      const response = await fetch("/log.csv?cache=" + Date.now());
      const text = await response.text();
      const lines = text.trim().split("\n");

      rows = [];

      for (let i = 1; i < lines.length; i++) 
      {
        const p = lines[i].split(",");

        if (p.length < 5) 
        {
          continue;
        }

        const datetime = p[0].trim();

        rows.push(
        {
          day: datetime.substring(0, 5),
          time: datetime.substring(6),
          temperature: Number(p[1]),
          humidity: Number(p[2]),
          light: Number(p[3]),
          soil: Number(p[4])
        });
      }

      fillDays();
      drawSelectedGraph();
    }

    function fillDays() 
    {
      const select = document.getElementById("daySelect");
      select.innerHTML = "";

      const days = [];

      for (const row of rows) 
      {
        if (!days.includes(row.day)) 
        {
          days.push(row.day);
        }
      }

      for (const day of days) 
      {
        const option = document.createElement("option");
        option.value = day;
        option.textContent = day;
        select.appendChild(option);
      }

      if (days.length > 0) 
      {
        select.value = days[days.length - 1];
      }
    }

    function drawSelectedGraph() 
    {
      const day = document.getElementById("daySelect").value;
      const key = document.getElementById("valueSelect").value;
      const dayRows = rows.filter(row => row.day === day);

      drawGraph(dayRows, key);
    }

    function getMinMax(dayRows, key) 
    {
      let min = Infinity;
      let max = -Infinity;

      for (const row of dayRows) 
      {
        const value = row[key];

        if (!Number.isNaN(value)) 
        {
          min = Math.min(min, value);
          max = Math.max(max, value);
        }
      }

      if (min === max) 
      {
        min -= 1;
        max += 1;
      }

      return { min, max };
    }

    function drawGraph(dayRows, key) 
    {
      const canvas = document.getElementById("chart");
      const ctx = canvas.getContext("2d");

      ctx.clearRect(0, 0, canvas.width, canvas.height);

      if (dayRows.length === 0) 
      {
        ctx.fillText("No data", 20, 30);
        return;
      }

      const info = values[key];
      const minMax = getMinMax(dayRows, key);

      const x0 = 70;
      const y0 = 30;
      const w = canvas.width - 110;
      const h = canvas.height - 90;

      ctx.strokeStyle = "#aaa";
      ctx.strokeRect(x0, y0, w, h);

      ctx.fillStyle = "#222";
      ctx.font = "12px Arial";
      ctx.fillText(minMax.max.toFixed(1) + " " + info.unit, 8, y0 + 5);
      ctx.fillText(minMax.min.toFixed(1) + " " + info.unit, 8, y0 + h);

      const labelCount = Math.min(6, dayRows.length);

      for (let i = 0; i < labelCount; i++) 
      {
        const index = Math.round(i * (dayRows.length - 1) / Math.max(labelCount - 1, 1));
        const x = x0 + index * w / Math.max(dayRows.length - 1, 1);

        ctx.beginPath();
        ctx.moveTo(x, y0 + h);
        ctx.lineTo(x, y0 + h + 5);
        ctx.stroke();

        ctx.fillText(dayRows[index].time, x - 15, canvas.height - 20);
      }

      ctx.beginPath();
      ctx.strokeStyle = "#0077cc";

      for (let i = 0; i < dayRows.length; i++) 
      {
        const value = dayRows[i][key];

        if (Number.isNaN(value)) 
        {
          continue;
        }

        const x = x0 + i * w / Math.max(dayRows.length - 1, 1);
        const percent = (value - minMax.min) / (minMax.max - minMax.min);
        const y = y0 + h - percent * h;

        if (i === 0) 
        {
          ctx.moveTo(x, y);
        } 
        else 
        {
          ctx.lineTo(x, y);
        }
      }

      ctx.stroke();
    }

    loadCsv();
  </script>
</body>
</html>
)rawliteral";
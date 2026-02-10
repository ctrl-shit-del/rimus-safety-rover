#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

const char* ssid = "Ping Vader";
const char* password = "12345678";

ESP8266WebServer server(80);

String latestData = "{\"a\":0,\"d\":0}";

// ---------- WEB PAGE ----------
void handleRoot() {
  String page = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>LiDAR Radar</title>
<style>
  body { background:#000; margin:0; overflow:hidden; }
  canvas { display:block; margin:auto; }
</style>
</head>
<body>
<canvas id="radar" width="400" height="400"></canvas>

<script>
const canvas = document.getElementById("radar");
const ctx = canvas.getContext("2d");
const cx = canvas.width/2;
const cy = canvas.height/2;

function drawRadar(angle, dist) {
  ctx.clearRect(0,0,400,400);

  // Grid
  ctx.strokeStyle = "#0a3";
  for(let r=50;r<=180;r+=50){
    ctx.beginPath();
    ctx.arc(cx,cy,r,0,Math.PI*2);
    ctx.stroke();
  }

  // Axis
  ctx.beginPath();
  ctx.moveTo(cx,cy);
  ctx.lineTo(cx,20);
  ctx.stroke();

  // Sweep line
  let rad = (angle-90) * Math.PI/180;
  let r = Math.min(dist,180);

  ctx.strokeStyle = "lime";
  ctx.beginPath();
  ctx.moveTo(cx,cy);
  ctx.lineTo(cx + r*Math.cos(rad), cy + r*Math.sin(rad));
  ctx.stroke();

  // Point
  ctx.fillStyle = "red";
  ctx.beginPath();
  ctx.arc(cx + r*Math.cos(rad), cy + r*Math.sin(rad), 4, 0, Math.PI*2);
  ctx.fill();
}

setInterval(()=>{
  fetch("/data")
    .then(res => res.json())
    .then(j => drawRadar(j.a, j.d));
}, 100);
</script>
</body>
</html>
)rawliteral";

  server.send(200, "text/html", page);
}

// ---------- DATA ENDPOINT ----------
void handleData() {
  server.send(200, "application/json", latestData);
}

void setup() {
  Serial.begin(115200);   // from Mega

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.begin();
}

void loop() {
  server.handleClient();

  if (Serial.available()) {
    String line = Serial.readStringUntil('\n');
    if (line.startsWith("{")) {
      latestData = line;  // trust Mega JSON
    }
  }
}

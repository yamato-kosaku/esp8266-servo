#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

const char* ssid = "Motor_Controller";
const char* password = "password123"; // 8文字以上

ESP8266WebServer server(80);

// シンプルな速度調節バーのHTML
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML>
<html>
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Motor Speed Controller</title>
  <style>
    body {
      background-color: #1a1a1a;
      color: #ffffff;
      font-family: sans-serif;
      text-align: center;
      margin-top: 50px;
    }
    .container {
      background: #2c2c2c;
      border-radius: 12px;
      max-width: 320px;
      margin: 0 auto;
      padding: 30px 20px;
      box-shadow: 0 8px 20px rgba(0,0,0,0.6);
    }
    h2 {
      margin-top: 0;
      font-size: 20px;
      color: #ffaa00;
    }
    .value-display {
      font-size: 24px;
      color: #00ffcc;
      margin: 20px 0;
      font-weight: bold;
    }
    .slider-container {
      display: flex;
      justify-content: center;
      align-items: center;
      margin: 20px 0;
    }
    .vertical-slider {
      -webkit-appearance: slider-vertical;
      width: 50px;
      height: 250px;
      background: #111;
      outline: none;
      border-radius: 10px;
    }
    .vertical-slider::-webkit-slider-thumb {
      -webkit-appearance: slider-vertical;
      background: #ffaa00;
      border: 2px solid #fff;
      border-radius: 6px;
      width: 50px;
      height: 40px;
      cursor: pointer;
    }
    .labels {
      display: flex;
      flex-direction: column;
      justify-content: space-between;
      height: 230px;
      font-size: 12px;
      color: #888;
      text-align: right;
      padding-right: 12px;
    }
  </style>
</head>
<body>

  <div class="container">
    <h2>モーター速度制御</h2>
    
    <div class="value-display">
      PWM: <span id="pwmValue">1000</span> 
    </div>

    <div class="slider-container">
      <div class="labels">
        <span>100% (2000)</span>
        <span>50% (1500)</span>
        <span>0% (1000)</span>
      </div>
      <input type="range" min="1000" max="2000" value="1000" class="vertical-slider" id="motorSlider" oninput="updatePWM(this.value)">
    </div>
  </div>

  <script>
    let lastSend = 0;

    function updatePWM(val) {
      document.getElementById("pwmValue").innerText = val;
      
      const now = Date.now();
      if (now - lastSend > 50 || val == 1000) {
        fetch("/set?val=" + val);
        lastSend = now;
      }
    }
  </script>

</body>
</html>
)rawliteral";

void handleRoot() {
  server.send_P(200, "text/html", index_html);
}

void handleSet() {
  if (server.hasArg("val")) {
    String val = server.arg("val");
    Serial.println(val); // Arduinoへ数値を送信
  }
  server.send(200, "text/plain", "OK");
}

void setup() {
  Serial.begin(9600);
  WiFi.softAP(ssid, password);

  server.on("/", handleRoot);
  server.on("/set", handleSet);
  server.begin();
}

void loop() {
  server.handleClient();
}
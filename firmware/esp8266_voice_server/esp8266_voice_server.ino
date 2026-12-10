#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <SoftwareSerial.h>

const char* ssid = "YOUR_PHONE_HOTSPOT_NAME";
const char* password = "YOUR_PHONE_HOTSPOT_PASSWORD";

SoftwareSerial unoSerial(14, 12); // D6 (GPIO12) TX -> Arduino Pin 2
ESP8266WebServer server(80);

const char MAIN_page[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>4WD Voice & Speed Rover</title>
  <style>
    body { font-family: sans-serif; background: #0b1628; color: #f8fafc; text-align: center; padding: 18px; }
    button { font-size: 17px; padding: 15px 22px; margin: 6px; border: none; border-radius: 10px; font-weight: bold; }
    .mic { background: #38bdf8; color: #04101f; width: 88%; max-width: 340px; font-size: 19px; }
    .mic.listening { background: #ef4444; color: #fff; }
    .dir { background: #1e293b; color: #e2e8f0; border: 1px solid #38bdf8; width: 100px; }
    .stop { background: #ef4444; color: #fff; width: 100px; }
    .slider-box { margin: 18px auto; max-width: 320px; background: #10203a; padding: 14px; border-radius: 10px; }
    input[type=range] { width: 100%; margin-top: 8px; }
    #log { margin-top: 12px; color: #38bdf8; font-family: monospace; font-size: 15px; }
  </style>
</head>
<body>
  <h2>4WD Voice Rover</h2>
  <button class="mic" id="micBtn" onclick="startVoice()">Tap & Speak Command</button>
  <div id="log">Ready (PWM Speed: 168)</div>

  <div class="slider-box">
    <div>PWM Speed (0-255): <b id="spdVal">168</b></div>
    <input type="range" id="spdSlider" min="0" max="255" value="168" onchange="setSpeed(this.value)" oninput="document.getElementById('spdVal').innerText=this.value">
  </div>

  <div>
    <div><button class="dir" onclick="sendCmd('F')">FWD</button></div>
    <div>
      <button class="dir" onclick="sendCmd('L')">LEFT</button>
      <button class="stop" onclick="sendCmd('S')">STOP</button>
      <button class="dir" onclick="sendCmd('R')">RIGHT</button>
    </div>
    <div><button class="dir" onclick="sendCmd('B')">BACK</button></div>
  </div>

<script>
function sendCmd(c) {
  document.getElementById('log').innerText = 'Sent: ' + c;
  fetch('/cmd?c=' + c);
}

function setSpeed(val) {
  val = Math.max(0, Math.min(255, parseInt(val)));
  document.getElementById('spdVal').innerText = val;
  document.getElementById('spdSlider').value = val;
  document.getElementById('log').innerText = 'Speed set to: ' + val;
  fetch('/speed?v=' + val);
}

function startVoice() {
  const SR = window.SpeechRecognition || window.webkitSpeechRecognition;
  if (!SR) { alert('Use Chrome for voice'); return; }
  const rec = new SR();
  rec.lang = 'en-US';
  const btn = document.getElementById('micBtn');
  btn.classList.add('listening');
  btn.innerText = 'Listening...';

  rec.onresult = (e) => {
    const txt = e.results[0][0].transcript.toLowerCase();
    document.getElementById('log').innerText = 'Heard: "' + txt + '"';
    const numMatch = txt.match(/\d+/);
    if (txt.includes('speed') && numMatch) {
      setSpeed(numMatch[0]);
    } else if (txt.includes('forward') || txt.includes('go')) sendCmd('F');
    else if (txt.includes('back') || txt.includes('reverse')) sendCmd('B');
    else if (txt.includes('left')) sendCmd('L');
    else if (txt.includes('right')) sendCmd('R');
    else if (txt.includes('stop')) sendCmd('S');
  };
  rec.onend = () => { btn.classList.remove('listening'); btn.innerText = 'Tap & Speak Command'; };
  rec.start();
}
</script>
</body>
</html>
)rawliteral";

void handleRoot() { server.send_P(200, "text/html", MAIN_page); }

void handleCmd() {
  if (server.hasArg("c") && server.arg("c").length() > 0) {
    unoSerial.print(server.arg("c").charAt(0));
  }
  server.send(200, "text/plain", "OK");
}

void handleSpeed() {
  if (server.hasArg("v")) {
    int spd = constrain(server.arg("v").toInt(), 0, 255);
    unoSerial.print('V');
    unoSerial.println(spd);
  }
  server.send(200, "text/plain", "OK");
}

void setup() {
  Serial.begin(9600);
  unoSerial.begin(9600);
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) { delay(500); }
  server.on("/", handleRoot);
  server.on("/cmd", handleCmd);
  server.on("/speed", handleSpeed);
  server.begin();
}

void loop() {
  server.handleClient();
}
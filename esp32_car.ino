#include <WiFi.h>
#include <WebServer.h>

const char* SSID = "ESP32-Car";
const char* PASS = "12345678";

const int ENA = 14, IN1 = 27, IN2 = 26;
const int ENB = 32, IN3 = 25, IN4 = 33;

WebServer server(80);
int speedValue = 200;
unsigned long lastCommand = 0;
bool moving = false;

void setMotor(int en, int a, int b, int dir) {
  digitalWrite(a, dir > 0);
  digitalWrite(b, dir < 0);
  analogWrite(en, dir == 0 ? 0 : speedValue);
}

void drive(int left, int right) {
  setMotor(ENA, IN1, IN2, left);
  setMotor(ENB, IN3, IN4, right);
  moving = left != 0 || right != 0;
}

const char PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html><head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,user-scalable=no">
<title>ESP32 Car</title>
<style>
  body{margin:0;background:#1f2a30;color:#eef3f4;font-family:system-ui,sans-serif;
       text-align:center;user-select:none;-webkit-user-select:none}
  h1{font-size:1.4rem;margin:24px}
  .pad{display:grid;grid-template-columns:repeat(3,90px);grid-auto-rows:90px;
       gap:12px;justify-content:center;touch-action:none}
  button{border:0;border-radius:18px;background:#f2b705;color:#1f2a30;
         font-size:2rem;touch-action:none}
  button.on{background:#fff}
  #s{background:#d9483b;color:#fff;font-size:1rem}
  input{width:280px;margin-top:28px}
</style></head><body>
<h1>ESP32 Car</h1>
<div class="pad">
  <span></span><button data-c="F" aria-label="Forward">&#9650;</button><span></span>
  <button data-c="L" aria-label="Rotate left">&#8634;</button>
  <button id="s" data-c="S">STOP</button>
  <button data-c="R" aria-label="Rotate right">&#8635;</button>
  <span></span><button data-c="B" aria-label="Backward">&#9660;</button><span></span>
</div>
<p>Speed <span id="v">200</span></p>
<input type="range" id="sp" min="120" max="255" value="200">
<script>
let timer = null, active = null;
const send = c => fetch('/cmd?c=' + c + '&s=' + sp.value).catch(()=>{});
function stop(){
  clearInterval(timer);
  if(active) active.classList.remove('on');
  active = null;
  send('S');
}
function start(btn){
  stop();
  if(btn.dataset.c === 'S') return;
  active = btn; btn.classList.add('on');
  send(btn.dataset.c);
  timer = setInterval(()=>send(btn.dataset.c), 200);
}
document.querySelectorAll('button').forEach(b=>{
  b.onpointerdown = e => { e.preventDefault(); start(b); };
  b.onpointerup = b.onpointercancel = b.onpointerleave = () => { if(active === b) stop(); };
  b.oncontextmenu = e => e.preventDefault();
});
sp.oninput = () => v.textContent = sp.value;

const keys = {ArrowUp:'F', ArrowDown:'B', ArrowLeft:'L', ArrowRight:'R'};
onkeydown = e => { const c = keys[e.key]; if(c && !e.repeat){ e.preventDefault(); start(document.querySelector('[data-c='+c+']')); } };
onkeyup = e => { if(keys[e.key]) stop(); };
onblur = stop;
</script>
</body></html>
)rawliteral";

void handleCommand() {
  if (server.hasArg("s")) speedValue = constrain(server.arg("s").toInt(), 0, 255);
  char c = server.arg("c").length() ? server.arg("c")[0] : 'S';

  if      (c == 'F') drive( 1,  1);
  else if (c == 'B') drive(-1, -1);
  else if (c == 'L') drive(-1,  1);
  else if (c == 'R') drive( 1, -1);
  else               drive( 0,  0);

  lastCommand = millis();
  server.send(200, "text/plain", "OK");
}

void setup() {
  Serial.begin(115200);
  for (int pin : {ENA, IN1, IN2, ENB, IN3, IN4}) pinMode(pin, OUTPUT);
  drive(0, 0);

  WiFi.softAP(SSID, PASS);
  Serial.print("Open http://");
  Serial.println(WiFi.softAPIP());

  server.on("/", []() { server.send_P(200, "text/html", PAGE); });
  server.on("/cmd", handleCommand);
  server.begin();
}

void loop() {
  server.handleClient();

  if (moving && millis() - lastCommand > 600) drive(0, 0);
}

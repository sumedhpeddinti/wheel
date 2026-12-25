// Robot car: ESP32 + L298N dual motor driver, driven from a web page.
//
// The browser repeats the current command while a button or key is held. If the
// commands stop arriving (page closed, Wi-Fi lost, phone locked), the car stops
// by itself after COMMAND_TIMEOUT_MS.
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

#if __has_include("secrets.h")
#include "secrets.h"
#else
#error "Copy include/secrets.example.h to include/secrets.h and fill in your own values"
#endif

// Motor A (left):  IN1, IN2.  Motor B (right): IN3, IN4.
const int IN1 = 18;
const int IN2 = 19;
const int IN3 = 21;
const int IN4 = 22;

// ENA and ENB together. HIGH = motors allowed, LOW = both motors off.
// The PCB (v1.1) holds this line low until the firmware drives it.
// With a ready-made L298N module: remove both EN jumpers and wire ENA and ENB
// to GPIO 23, with a 10k resistor from GPIO 23 to GND.
const int MOTOR_EN = 23;

const uint32_t COMMAND_TIMEOUT_MS = 600; // stop when no command arrives for this long
const uint32_t BRAKE_MS = 500;           // brake this long, then switch the driver off

const char* ssid = WIFI_SSID;
const char* password = WIFI_PASSWORD;

WebServer server(80);

portMUX_TYPE motorLock = portMUX_INITIALIZER_UNLOCKED;
bool moving = false;       // guarded by motorLock
uint32_t lastCommand = 0;  // guarded by motorLock
uint32_t stoppedAt = 0;    // guarded by motorLock

// Call with motorLock held.
static void writeInputs(bool in1, bool in2, bool in3, bool in4) {
  digitalWrite(IN1, in1);
  digitalWrite(IN2, in2);
  digitalWrite(IN3, in3);
  digitalWrite(IN4, in4);
}

void drive(bool leftForward, bool rightForward) {
  portENTER_CRITICAL(&motorLock);
  writeInputs(leftForward, !leftForward, rightForward, !rightForward);
  digitalWrite(MOTOR_EN, HIGH);
  moving = true;
  lastCommand = millis();
  portEXIT_CRITICAL(&motorLock);
}

void stopMotors() {
  portENTER_CRITICAL(&motorLock);
  writeInputs(LOW, LOW, LOW, LOW); // both outputs low = brake
  if (moving) stoppedAt = millis();
  moving = false;
  portEXIT_CRITICAL(&motorLock);
}

// Runs on its own, so a slow web request cannot delay the stop.
void motorWatchdog(void*) {
  for (;;) {
    bool linkUp = WiFi.status() == WL_CONNECTED;
    portENTER_CRITICAL(&motorLock);
    uint32_t now = millis();
    if (moving && (!linkUp || now - lastCommand > COMMAND_TIMEOUT_MS)) {
      writeInputs(LOW, LOW, LOW, LOW);
      moving = false;
      stoppedAt = now;
    }
    if (!moving && now - stoppedAt > BRAKE_MS) digitalWrite(MOTOR_EN, LOW);
    portEXIT_CRITICAL(&motorLock);
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}

const char PAGE[] PROGMEM = R"HTML(<!DOCTYPE html>
<html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,user-scalable=no">
<title>Robot car</title>
<style>
body{font-family:sans-serif;text-align:center;margin:16px;user-select:none;-webkit-user-select:none}
.pad{display:grid;grid-template-columns:repeat(3,1fr);gap:10px;max-width:360px;margin:auto}
button{font-size:18px;padding:26px 0;border-radius:12px;border:1px solid #888;background:#eee;touch-action:none;-webkit-touch-callout:none}
button.on{background:#2b7de9;color:#fff}
#stop{background:#d33;color:#fff}
#msg{min-height:1.4em}
</style></head><body>
<h2>Robot car</h2>
<div class="pad">
<span></span><button data-c="forward">Forward</button><span></span>
<button data-c="left">Left</button><button id="stop">Stop</button><button data-c="right">Right</button>
<span></span><button data-c="backward">Back</button><span></span>
</div>
<p id="msg"></p>
<p>Hold a button to drive, let go to stop.<br>Keyboard: hold W, A, S or D. Space stops.</p>
<script>
var want='stop', acked='', wake=null, KEYS={w:'forward',s:'backward',a:'left',d:'right'}, held='';
var msg=document.getElementById('msg'), btns=document.querySelectorAll('[data-c]');
function set(c){
  want=c;
  btns.forEach(function(b){b.classList.toggle('on',b.dataset.c===c)});
  if(wake)wake();
}
function nap(ms){return new Promise(function(r){var t=setTimeout(done,ms);function done(){clearTimeout(t);wake=null;r()}wake=done})}
// One request at a time, always with the newest command, so an old "forward" cannot overtake a "stop".
async function run(){
  for(;;){
    if(want==='stop'&&acked==='stop'){await nap(1000);continue}
    var c=want, ac=new AbortController(), t=setTimeout(function(){ac.abort()},500);
    try{var r=await fetch('/'+c,{method:'POST',signal:ac.signal});acked=r.ok?c:'';msg.textContent=r.ok?'':'Car refused the command'}
    catch(e){acked='';msg.textContent='No connection to the car'}
    clearTimeout(t);
    if(want===c)await nap(200);
  }
}
function halt(){held='';set('stop')}
btns.forEach(function(b){
  b.addEventListener('pointerdown',function(e){e.preventDefault();b.setPointerCapture(e.pointerId);set(b.dataset.c)});
  ['pointerup','pointercancel','lostpointercapture'].forEach(function(n){b.addEventListener(n,function(){if(want===b.dataset.c)halt()})});
});
document.getElementById('stop').addEventListener('pointerdown',halt);
document.addEventListener('contextmenu',function(e){e.preventDefault()});
document.addEventListener('keydown',function(e){
  if(e.key===' '){e.preventDefault();halt();return}
  var k=e.key.toLowerCase();
  if(KEYS[k]&&!e.repeat&&!e.ctrlKey&&!e.metaKey&&!e.altKey){held=k;set(KEYS[k])}
});
document.addEventListener('keyup',function(e){if(e.key.toLowerCase()===held)halt()});
window.addEventListener('blur',halt);
document.addEventListener('visibilitychange',function(){if(document.hidden)halt()});
window.addEventListener('pagehide',function(){navigator.sendBeacon('/stop')});
run();
</script></body></html>)HTML";

void setup() {
  // Motors off before anything else. The level is set before the pin becomes an output.
  digitalWrite(MOTOR_EN, LOW);
  pinMode(MOTOR_EN, OUTPUT);
  digitalWrite(MOTOR_EN, LOW);
  for (int pin : {IN1, IN2, IN3, IN4}) {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
  }

  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Connected! IP address: ");
  Serial.println(WiFi.localIP());

  xTaskCreate(motorWatchdog, "motorWatchdog", 3072, nullptr, 5, nullptr);

  server.on("/", HTTP_GET, []() { server.send_P(200, "text/html", PAGE); });
  server.on("/forward", HTTP_POST, []() { drive(true, true); server.send(204); });
  server.on("/backward", HTTP_POST, []() { drive(false, false); server.send(204); });
  server.on("/left", HTTP_POST, []() { drive(false, true); server.send(204); });
  server.on("/right", HTTP_POST, []() { drive(true, false); server.send(204); });
  server.on("/stop", HTTP_POST, []() { stopMotors(); server.send(204); });
  server.begin();
}

void loop() {
  server.handleClient();
  static uint32_t lastPrint = 0;
  if (millis() - lastPrint > 5000) {
    Serial.print("Current IP address: ");
    Serial.println(WiFi.localIP());
    lastPrint = millis();
  }
}

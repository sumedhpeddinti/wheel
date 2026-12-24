// L298N Motor Driver Control (Arduino UNO/Nano, ENA/ENB jumpers ON)
#include <Arduino.h>


#include <WiFi.h>
#include <WebServer.h>

#if __has_include("secrets.h")
#include "secrets.h"
#else
#error "Copy include/secrets.example.h to include/secrets.h and fill in your own values"
#endif

// L298N Motor Driver Control (ESP32, ENA/ENB jumpers ON)
// Pin mapping for ESP32:
// Motor A: IN1 (GPIO 18), IN2 (GPIO 19)
// Motor B: IN3 (GPIO 21), IN4 (GPIO 22)
const int IN1 = 18; // GPIO 18
const int IN2 = 19; // GPIO 19
const int IN3 = 21; // GPIO 21
const int IN4 = 22; // GPIO 22

// WiFi credentials, from include/secrets.h
const char* ssid = WIFI_SSID;
const char* password = WIFI_PASSWORD;

WebServer server(80);

void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void moveBackward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}


void steerLeft() {
  // Left steer: left motor backward, right motor forward
  digitalWrite(IN1, LOW);   // Left motor backward
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);  // Right motor forward
  digitalWrite(IN4, LOW);
}

void steerRight() {
  // Right steer: left motor forward, right motor backward
  digitalWrite(IN1, HIGH);  // Left motor forward
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);   // Right motor backward
  digitalWrite(IN4, HIGH);
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}



void handleRoot() {
  String html = "<html><body>"
                "<h2>ESP32 Motor Control</h2>"
                "<form action='/forward' method='POST'><button type='submit'>Forward</button></form>"
                "<form action='/backward' method='POST'><button type='submit'>Backward</button></form>"
                "<form action='/left' method='POST'><button type='submit'>Left Steer</button></form>"
                "<form action='/right' method='POST'><button type='submit'>Right Steer</button></form>"
                "<form action='/stop' method='POST'><button type='submit'>Stop</button></form>"
                "<p>Use keyboard: W = Forward, S = Backward, A = Left, D = Right, Space = Stop</p>"
                "<script>"
                "var pressed = {};"
                "document.addEventListener('keydown', function(e) {"
                "  if (pressed[e.key]) return;"
                "  pressed[e.key] = true;"
                "  var url = '';"
                "  if (e.key === 'w' || e.key === 'W') url = '/forward';"
                "  else if (e.key === 's' || e.key === 'S') url = '/backward';"
                "  else if (e.key === 'a' || e.key === 'A') url = '/left';"
                "  else if (e.key === 'd' || e.key === 'D') url = '/right';"
                "  if (url) fetch(url, {method: 'POST'});"
                "});"
                "document.addEventListener('keyup', function(e) {"
                "  if (pressed[e.key]) {"
                "    fetch('/stop', {method: 'POST'});"
                "    pressed[e.key] = false;"
                "  }"
                "});"
                "</script>"
                "</body></html>";
  server.send(200, "text/html", html);
}


void handleForward() {
  moveForward();
  server.sendHeader("Location", "/", true);
  server.send(302, "text/plain", "");
}

void handleBackward() {
  moveBackward();
  server.sendHeader("Location", "/", true);
  server.send(302, "text/plain", "");
}

void handleLeft() {
  steerLeft();
  server.sendHeader("Location", "/", true);
  server.send(302, "text/plain", "");
}

void handleRight() {
  steerRight();
  server.sendHeader("Location", "/", true);
  server.send(302, "text/plain", "");
}

void handleStop() {
  stopMotors();
  server.sendHeader("Location", "/", true);
  server.send(302, "text/plain", "");
}

void setup() {
  delay(2000); // Give time to open Serial Monitor
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  stopMotors();

  WiFi.begin(ssid, password);
  Serial.begin(115200);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Connected! IP address: ");
  Serial.println(WiFi.localIP());

  server.on("/", HTTP_GET, handleRoot);
  server.on("/forward", HTTP_POST, handleForward);
  server.on("/backward", HTTP_POST, handleBackward);
  server.on("/left", HTTP_POST, handleLeft);
  server.on("/right", HTTP_POST, handleRight);
  server.on("/stop", HTTP_POST, handleStop);
  server.begin();
}

void loop() {
  server.handleClient();
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint > 5000) {
    Serial.print("Current IP address: ");
    Serial.println(WiFi.localIP());
    lastPrint = millis();
  }
}
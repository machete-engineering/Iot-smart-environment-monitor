#include <HTTPClient.h>
#include <WiFi.h>
#include <WebServer.h>
#include "DHT.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define DHTPIN 15
#define DHTTYPE DHT22
#define LEDPIN 18

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

const char* ssid = "Wokwi-GUEST";
const char* password = "";
const char* writeAPIKey = "YOUR_WRITE_API_KEY";

DHT dht(DHTPIN, DHTTYPE);

Adafruit_SSD1306 display(128, 64, &Wire, -1);

WebServer server(80);

float temperature = 0;
float humidity = 0;
bool highTemperature = false;

void handleRoot() {
  String page = R"rawliteral(
  <!DOCTYPE html>
  <html>
  <head>
    <title>Smart Environment Monitor</title>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <meta http-equiv="refresh" content="3">
    <style>
      body {
        font-family: Arial;
        text-align: center;
        background: #eef2f3;
        padding: 20px;
      }
      .card {
        background: white;
        padding: 20px;
        margin: 15px auto;
        max-width: 350px;
        border-radius: 12px;
      }
      .value {
        font-size: 32px;
        font-weight: bold;
      }
      .normal { color: green; }
      .warning { color: red; }
    </style>
  </head>
  <body>
    <h1>Smart Environment Monitor</h1>

    <div class="card">
      <h2>Temperature</h2>
      <p class="value">)rawliteral";

  page += String(temperature, 1);
  page += R"rawliteral( &deg;C</p>
    </div>

    <div class="card">
      <h2>Humidity</h2>
      <p class="value">)rawliteral";

  page += String(humidity, 1);
  page += R"rawliteral( %</p>
    </div>

    <div class="card">
      <h2>System Status</h2>
      <p class="value )rawliteral";

  page += highTemperature ? "warning" : "normal";

  page += R"rawliteral(">)rawliteral";
  page += highTemperature ? "HIGH TEMPERATURE WARNING" : "NORMAL";
  page += R"rawliteral(</p>
    </div>

    <p>ESP32 IoT Monitoring System</p>
  </body>
  </html>
  )rawliteral";

  server.send(200, "text/html", page);
}

void sendToThingSpeak(float temp, float hum, int alert) {

  HTTPClient http;

  String url = "http://api.thingspeak.com/update?api_key=";
  url += writeAPIKey;
  url += "&field1=" + String(temp, 1);
  url += "&field2=" + String(hum, 1);
  url += "&field3=" + String(alert);

  http.begin(url);

  int response = http.GET();

  if (response > 0) {
    String result = http.getString();

    Serial.print("ThingSpeak response: ");
    Serial.println(result);

    if (result.toInt() > 0) {
      Serial.println("Data uploaded successfully!");
    } else {
      Serial.println("Upload rejected. Check API key or rate limit.");
    }
  }
  else {
    Serial.println("ThingSpeak connection failed!");
  }

  http.end();
}

void setup() {
  Serial.begin(115200);

  pinMode(LEDPIN, OUTPUT);

  dht.begin();
  Wire.begin(21, 22);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found!");
    while (true);
  }

  display.setTextColor(SSD1306_WHITE);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password, 6);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.begin();

  Serial.println("Web Server Started!");
}

void loop() {
  static unsigned long lastUpload = 0;
  server.handleClient();

  static unsigned long lastReading = 0;

  if (millis() - lastReading >= 2000) {
    lastReading = millis();

    float newTemperature = dht.readTemperature();
    float newHumidity = dht.readHumidity();

    if (isnan(newTemperature) || isnan(newHumidity)) {
      Serial.println("Sensor reading failed!");
      return;
    }

    temperature = newTemperature;
    humidity = newHumidity;

    highTemperature = temperature >= 30.0;

    digitalWrite(LEDPIN, highTemperature ? HIGH : LOW);

    display.clearDisplay();

    display.setTextSize(1);
    display.setCursor(5, 0);
    display.println("ENVIRONMENT MONITOR");

    display.drawLine(0, 12, 128, 12, SSD1306_WHITE);

    display.setCursor(5, 20);
    display.print("Temperature: ");
    display.print(temperature, 1);
    display.println(" C");

    display.setCursor(5, 35);
    display.print("Humidity: ");
    display.print(humidity, 1);
    display.println("%");

    display.setCursor(5, 52);

    if (highTemperature) {
      display.println("HIGH TEMP WARNING!");
    } else {
      display.println("STATUS: NORMAL");
    }
    if (millis() - lastUpload >= 20000) {

  lastUpload = millis();

  sendToThingSpeak(
    temperature,
    humidity,
    highTemperature ? 1 : 0
  );
}

    display.display();

    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.print(" C | Humidity: ");
    Serial.print(humidity);
    Serial.println(" %");
  }
}


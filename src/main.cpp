#include <ESP8266WiFi.h>
#include <ESP8266mDNS.h>
#include <WiFiUdp.h>
#include <ArduinoOTA.h>

#define BlinkyPin 2

// AP Credentials (password must be at least 8 characters)
const char* ap_ssid = "ESP8266OTA";
const char* ap_password = "ESP8266OTA";

unsigned long previousMillis = 0;
bool ledState = LOW;

void SetupOTA();

void setup() {
  SetupOTA();
}

void loop() {
  ArduinoOTA.handle();

  // Non-blocking blink + print every 1000ms so OTA stays responsive
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= 1000) {
    previousMillis = currentMillis;
    ledState = !ledState;
    digitalWrite(BlinkyPin, ledState);
    Serial.println("Hello World");
  }
}

void SetupOTA() {
  pinMode(BlinkyPin, OUTPUT);
  Serial.begin(115200);
  Serial.println("\nBooting in AP Mode...");

  WiFi.mode(WIFI_AP);
  WiFi.softAP(ap_ssid, ap_password);

  // Default AP IP is always 192.168.4.1
  IPAddress myIP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(myIP);

  ArduinoOTA.onStart([]() {
    Serial.println("Start");
  });
  ArduinoOTA.onEnd([]() {
    Serial.println("\nEnd");
  });
  ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
    Serial.printf("Progress: %u%%\r", (progress / (total / 100)));
  });
  ArduinoOTA.onError([](ota_error_t error) {
    Serial.printf("Error[%u]: ", error);
    if (error == OTA_AUTH_ERROR) Serial.println("Auth Failed");
    else if (error == OTA_BEGIN_ERROR) Serial.println("Begin Failed");
    else if (error == OTA_CONNECT_ERROR) Serial.println("Connect Failed");
    else if (error == OTA_RECEIVE_ERROR) Serial.println("Receive Failed");
    else if (error == OTA_END_ERROR) Serial.println("End Failed");
  });

  ArduinoOTA.begin();
  Serial.println("OTA Ready");
}

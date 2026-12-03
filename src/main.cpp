#include <ESP8266WiFi.h>
#include <ESP8266mDNS.h>
#include <WiFiUdp.h>
#include <ArduinoOTA.h>
#define BlinkyPin 2
void SetupOTA();

// Replace with your network credentials
//const char* ssid = "ESP8266OTA";
//const char* password = "ESP8266OTA";
const char* ssid = "Redmi 13C";
const char* password = "manuprakash";

uint8_t timeout;
void setup() 
{
    SetupOTA();
}

void loop() {
  ArduinoOTA.handle();
  digitalWrite(BlinkyPin,HIGH);
  delay(100);
  digitalWrite(BlinkyPin,LOW);
  delay(100);
  Serial.println("Hello World");
  delay(1000);
}

void SetupOTA()
{
    timeout = 0;
    pinMode(BlinkyPin,OUTPUT);
	Serial.begin(115200);
	Serial.println("Booting");
	WiFi.mode(WIFI_STA);
	WiFi.begin(ssid, password);

	while (WiFi.waitForConnectResult() != WL_CONNECTED) 
	{
		//use mobile hotspot anc connect laptop
		timeout++;
		if(timeout==5)
		{
			break;//dont try after 10s
		}
		Serial.println("Connection Failed! Rebooting...");
		delay(5000);
		//ESP.restart();
	}

  // Port defaults to 8266
  // ArduinoOTA.setPort(8266);

  // Hostname defaults to esp8266-[ChipID]
  // ArduinoOTA.setHostname("myesp8266");

  // No authentication by default
  // ArduinoOTA.setPassword((const char *)"123");

ArduinoOTA.onStart([]() 
{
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
  Serial.println("Ready");
  Serial.print("IP address: ");
  //======================================
  //note this ip and change platformio.ini
  //upload_port = 192.168.38.126
  //======================================
  Serial.println(WiFi.localIP());
}
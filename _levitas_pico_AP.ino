/*
Bot programming code: Written on CPP modified to work on Arduino IDE
Written for and by Electronics & Robotics Club, IIT Bombay with assistance from internet resources.

For: Raspberry Pi Pico W to navigate a 4-wheeled bot based on differential drive(INCOMPLETE)
NOTE: ALL LIBRARIES COME PREINSTALLED IN YOUR ARDUINO IDE, YOU AREN'T EXPECTED TO INSTALL ANYTHING EXTRA OTHER THAN WHAT WAS TAUGHT IN GET CODIFIED.
©ERC // MIT License 2024 
*/

#include <WiFi.h>
#include <typeinfo>
#include <string.h>
#include <stdio.h>

// SSID and password for the access point
const char* ssid = "PicoW_AP";      //Enter your team name as the SSID here
const char* password = "12345678";  // Make a good password!

// Create a WiFiServer object for the TCP server
WiFiServer server(80);

void setup() {
  // Start Serial for debugging
  Serial.begin(115200);

  // Set up the access point
  Serial.println("Setting up WiFi AP...");
  WiFi.softAP(ssid, password);

  IPAddress IP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(IP);

  // Start the server
  server.begin();

  WiFiClient client = server.available();
  if (client) {
    Serial.println("Client is connected");
  }
}

void loop() {
  // Check if a client has connected
  WiFiClient client = server.available();
  //if (client) {
  //while (client.connected()) {
  if (client.available()) {
    digitalWrite(LED_BUILTIN, HIGH);
    String request = client.readStringUntil('\n');
    Serial.println(WiFi.softAPIP());
    Serial.print("Received data: ");
    Serial.println(request);
  }
  delay(10);
}
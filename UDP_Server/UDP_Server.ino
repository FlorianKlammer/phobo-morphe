#include <WiFi.h>
#include <WiFiUdp.h>
#include <Adafruit_NeoPixel.h>
#include <ArduinoOTA.h>

#define NUMPIXELS 4
// --- Network Settings ---
IPAddress local_IP(192, 168, 0, 212);
IPAddress gateway(192, 168, 0, 1);
IPAddress subnet(255, 255, 255, 0);

// --- UDP Settings ---
WiFiUDP udp;
unsigned int localUdpPort = 4210;  // Port to listen on
char incomingPacket[255];          // Buffer for incoming data
char replyPacket[] = "Acknowledged";  // Response message

// --- LED Settings ---
struct LEDData{
  uint8_t r;
  uint8_t g;
  uint8_t b;
};
const int ledpin = 16;
LEDData leds[NUMPIXELS];
Adafruit_NeoPixel pixels(NUMPIXELS, ledpin, NEO_GRB + NEO_KHZ800);


void setup() {
  Serial.begin(115200);
  pixels.begin();
  for(int i = 0; i <NUMPIXELS; i++){
    pixels.setPixelColor(i, pixels.Color(0,0,255));
  }
  pixels.show();
  // 1. Configure Static IP
  if (!WiFi.config(local_IP, gateway, subnet)) {
    Serial.println("STA Failed to configure");
  }

  // 2. Connect to WiFi
  WiFi.begin("Phobo-Morphe", "phobo-morphe");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected.");
  Serial.print("ESP32 IP: ");
  Serial.println(WiFi.localIP());
  Serial.print("Subnet Mask: ");
  Serial.println(WiFi.subnetMask());
  Serial.print("Gateway: ");
  Serial.println(WiFi.gatewayIP());
  // 3. Start UDP Server
  udp.begin(localUdpPort);
  Serial.printf("UDP server listening on IP %s, port %d\n", WiFi.localIP().toString().c_str(), localUdpPort);

  ArduinoOTA.begin();
  Serial.println("Started OTA");
}

int framecount = 0;
void loop() {
  ArduinoOTA.handle();
  
  int packetSize = udp.parsePacket();

  if (packetSize > 0) {
    // If it's the correct size for our 4 LEDs (12 bytes)
    if (packetSize == sizeof(leds)) {
      udp.read((char*)leds, sizeof(leds));
      for (int i = 0; i < NUMPIXELS; i++) {
        pixels.setPixelColor(i, pixels.Color(leds[i].r, leds[i].g, leds[i].b));
      }
      pixels.show();
      Serial.println("Valid frame applied.");
    } 
    else {
      // CRITICAL: If the size is wrong, we still MUST read it to clear the buffer
      Serial.printf("Wrong size received: %d. Expected: %d. Clearing buffer...\n", packetSize, sizeof(leds));
      udp.flush(); // This dumps the remaining data in the current packet
    }
  }
  
  // yield() helps the WiFi stack stay stable during high-speed loops
  yield(); 
}
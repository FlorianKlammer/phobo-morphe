#include "WiFi.h"
#include <Adafruit_NeoPixel.h>

#define NUMPIXELS 16

const char* ssid = "Phobo-Morphe";
const char* password = "phobo-morphe";
const int ledpin = 12;

const char* html = R""""(
HTTP/1.1 200 OK
Content-type:text/html

<!DOCTYPE html>
<html>
<head>
  <title>ESP32 Controller</title>
  <style>
    body { text-align: center; font-family: Arial, sans-serif; }    
    button { background-color: slateblue; color: white; border: none; width: 50px; height: 30px; }
    button:hover { background-color: darkslateblue; }    
    button:active { background-color: mediumslateblue; }    
  </style>  
</head>
<body>
  <h1>ESP32 Controller</h1>
  <p>LED:
    <a href="/led/on"><button>ON</button></a>
    <a href="/led/off"><button>OFF</button></a>
  </p>
</body>
</html>
)"""";

Adafruit_NeoPixel pixels(NUMPIXELS, ledpin, NEO_GRB + NEO_KHZ800);

WiFiServer server(80);

void setup() {
  // put your setup code here, to run once:
  pixels.begin();
  Serial.begin(9600);
  Serial.println("\n");
  delay(10);
  WiFi.begin(ssid, password);
  int i = 0;
  while(WiFi.status() != WL_CONNECTED){
    delay(500);
    Serial.print(".");
    Serial.print(i);
    i++;
  }
  Serial.println("");
  Serial.println("IP Address: ");
  Serial.println(WiFi.localIP());

  server.begin();
}

void loop() {
  // put your main code here, to run repeatedly:
  WiFiClient client = server.accept();

  if(client){
    String currentLine = "";
    while(client.connected()){
      if(client.available()){
        char c = client.read();
        Serial.write(c);

        if(c=='\n'){
          if(currentLine.length() == 0){
            client.println(html);
            break;
          } else{
            currentLine = "";
          }
        } else if(c != '\r'){
          currentLine += c;
        }

        // Execute Commands
        if(currentLine.endsWith("GET /led/on")){
          pixels.setPixelColor(1, pixels.Color(255, 0,0));
          pixels.show();
        }

        if(currentLine.endsWith("GET /led/off")){
          pixels.clear();
        }
      }

    }

  }
}

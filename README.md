# phobo morphé
Codebase / Ressources for Cornelia Vorreiters Master Project "Phobo Morphé" (Working Title) Light Sculpture inspired by the Nordic Pixel Forest.



### Ressources

Micrcontroller Brand 1: 
    ESP32-WROOM-32
    ESP32-DEV-BD38

Link to Datasheet: https://docs.rs-online.com/6da2/A700000011181322.pdf

Learn ESP32: https://docs.espressif.com/projects/esp-idf/en/stable/esp32/get-started/index.html

Drivers needed for USB Connection: https://www.silabs.com/software-and-tools/usb-to-uart-bridge-vcp-drivers?s_kwcid=AL%2116736%213%21731133719411%21b%21%21g%21%21&gad_source=1&gad_campaignid=22178981279&gbraid=0AAAAAD_h18leUZi93Exw-LubUV320f8Hg&gclid=CjwKCAjwg_nNBhAGEiwAiYPYA-PABM9akVfxLAdpgOOJeOWOAmXgxAaJvKJKX590qdHskTS-uDbCLhoCCtUQAvD_BwE&tab=downloads

    - CP210x VCP Windows
    - CP210x Windows Drivers


Since I'm using the Arduino IDE I needed to install the esp32 by Espressif Systems Library under Board Manager. For uploading I selected the ESP32-WROOM-DA Module. After compiling the programm, while it says connecting long press IO0 Button on the ESP until it starts writing to memory.

For writing to the LEDs I'm currently using the Adafruit_Neopixel Library. An Alternative would be FastLED (I'm just not familiar with it yet).


### TODO

- Implement Webserver Functionality
- Implement OSC Protocol for access of LEDs with (probably) Touchdesigner for complex Visual Effects and easy Audio Reactivity. 
    - Alternative: Since it's based on a Video, there's also the possibility of parsing the Videos for the LEDs and then just pressing play. Will have to test which one makes more sense.




#include <Arduino.h>
// this code recieves "testing" from ATmega through Uart, and prints it to 
// Arduino serial monitor. It also sends it over bluetooth
HardwareSerial RocketUART(1);

void setup() {
    Serial.begin(115200);

    RocketUART.begin(9600, SERIAL_8N1, RX, -1);

    delay(2000);
    Serial.println("ESP32 ready!");
}

void loop() {
    while (RocketUART.available()) {
        char c = RocketUART.read();
        Serial.write(c);
    }
}
//This code follows the Espressif Arduino-ESP32 BLE Notify example-  Espressif Arduino-ESP32 BLE Notify Example
 //* https://github.com/espressif/arduino-esp32/blob/master/libraries/BLE/examples/Notify/Notify.ino
 //*
 //* Modified to receive IMU measurements from the
 //* ATmega328PB through UART at 9600 baud and
 //* transmit measurements to a laptop using BLE.
#include <BLEDevice.h> //   initialize bluetooth
#include <BLEServer.h> // create bluetooth server
#include <BLEUtils.h> // these are supporting bluetooth functions
#include <BLE2902.h> //enable client notification subscriptions

// IDs used to identify the Bluetooth service and data
#define SERVICE_UUID "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define CHARACTERISTIC_UUID "beb5483e-36e1-4688-b7f5-ea07361b26a8"

// storing the bLuetooth data
BLECharacteristic *pCharacteristic;

//stores data from the ATMEGA
String message = "";

void setup()
{
    //set up serial monitor
    Serial.begin(115200);
    Serial1.begin(9600, SERIAL_8N1, 38, -1);
    // set up UART at 9600 Baud, using GPIO38 as RX
    //set up Bluetooth device name
    BLEDevice::init("Rocket IMU");
    // create bluetooth server
    BLEServer *pServer = BLEDevice::createServer();
    //create bluetooth service
    BLEService *pService =
        pServer->createService(SERVICE_UUID);
    // this lets the laptop read and recieve new data
    pCharacteristic = pService->createCharacteristic(
        CHARACTERISTIC_UUID,
        BLECharacteristic::PROPERTY_READ |
        BLECharacteristic::PROPERTY_NOTIFY
    );
// this allows the laptop to recieve notifications
    pCharacteristic->addDescriptor(new BLE2902());
    //start bluetooth service
    pService->start();
// make esp32 discoverable over BT
    BLEDevice::getAdvertising()->addServiceUUID(SERVICE_UUID);
    BLEDevice::startAdvertising();

    Serial.println("Bluetooth ready");
}

void loop()
{
    // check if there is data from ATMEGA
    while (Serial1.available())
    {
        char c = Serial1.read();
Serial.print(c);  // DEBUG: print every received character
        if (c == '\n')
        {
            Serial.print("BLE transmitting: ");
            Serial.println(message);
            //store message in bluetooth characteristic
            pCharacteristic->setValue(message.c_str());
          //send message to laptop
            pCharacteristic->notify();

            message = "";
        }
        else if (c != '\r')
        {
            message += c;
        }
    }
}

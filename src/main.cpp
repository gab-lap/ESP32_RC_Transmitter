#include <Arduino.h>
#include <SPI.h>
#include <RF24.h>


#define CE_PIN   4 
#define CSN_PIN  5 

#define SCK_PIN  18 
#define MISO_PIN 19   
#define MOSI_PIN 23  

// Joystick Pins
const int J1VRxPin = 32;
const int J1VRyPin = 33;
const int J2VRxPin = 35;
const int J2VRyPin = 34;

// Data struct to send
struct DataPackage {
  int j1x = 2048;
  int j1y = 2048;
  int j2x = 2048;
  int j2y = 2048;
};

DataPackage data;
RF24 radio(CE_PIN, CSN_PIN);
uint8_t address[6] = "00001";

void setup() {
  Serial.begin(115200);
  
  // Custom SPI bus initialization
  SPI.begin(SCK_PIN, MISO_PIN, MOSI_PIN, CSN_PIN);

  if (!radio.begin()) {
    Serial.println("nRF24 not found");
    while (1);
  }
  radio.setChannel(110);

  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_LOW); 
  radio.setDataRate(RF24_250KBPS);
  radio.stopListening();
  
  Serial.println("Transmitter Ready!");
}

void loop() {
  // Raw joystick readings
  data.j1x = analogRead(J1VRxPin);
  data.j1y = analogRead(J1VRyPin);
  data.j2x = analogRead(J2VRxPin);
  data.j2y = analogRead(J2VRyPin);

  // Send data package
  bool report = radio.write(&data, sizeof(DataPackage));

  if (report) {
    Serial.printf("RAW Sent -> J1:%d,%d | J2:%d,%d\n", data.j1x, data.j1y, data.j2x, data.j2y);
  } else {
    Serial.println("Transmission failed.");
  }

  delay(20); 
}
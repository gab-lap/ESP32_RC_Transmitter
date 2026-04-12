#include <Arduino.h>
#include <SPI.h>
#include <RF24.h>
#include "calibration.h"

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
const int J1ButtonPin = 25;
const int J2ButtonPin = 26;

// Data struct to send
JoysticksRestingPositions restingPositions;
DataPackage data;
RF24 radio(CE_PIN, CSN_PIN);
uint8_t address[6] = "00001";

void setup() {
  Serial.begin(115200);
  pinMode(J1ButtonPin, INPUT_PULLUP);
  pinMode(J2ButtonPin, INPUT_PULLUP);
  Serial.print("Size of struct: "); Serial.println(sizeof(DataPackage));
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

  restingPositions = calibrateJoysticks(J1VRxPin, J1VRyPin, J2VRxPin, J2VRyPin);
  Serial.println("Calibration complete! You can now use the controller");
}

void loop() {
  
  int deadZone = 12;

  data.j1x = processJoystick(analogRead(J1VRxPin), restingPositions.j1x, deadZone);
  data.j1y = processJoystick(analogRead(J1VRyPin), restingPositions.j1y, deadZone);
  data.j2x = processJoystick(analogRead(J2VRxPin), restingPositions.j2x, deadZone);
  data.j2y = processJoystick(analogRead(J2VRyPin), restingPositions.j2y, deadZone);
  data.j1b = uint8_t(digitalRead(J1ButtonPin));
  data.j2b = uint8_t(digitalRead(J2ButtonPin));
  // Send data package
  bool report = radio.write(&data, sizeof(DataPackage));

  if (report) {
    Serial.print("RAW Sent -> J1 X:"); Serial.print(data.j1x);
    Serial.print(" Y:");   Serial.print(data.j1y);
    Serial.print("  |  ");
    Serial.print("J2 X:"); Serial.print(data.j2x);
    Serial.print(" Y:");   Serial.print(data.j2y);

    Serial.print("     Computed Resting Positions -> ");
    Serial.print(" J1X:");   Serial.print(restingPositions.j1x);
    Serial.print(" J1Y:");   Serial.print(restingPositions.j1y);
    Serial.print("  |  ");
    Serial.print(" J2X:");   Serial.print(restingPositions.j2x);
    Serial.print(" J2Y:");   Serial.print(restingPositions.j2y);
    Serial.print(" J1Button:");   Serial.print(data.j1b);
    Serial.print(" J2Button:");   Serial.println(data.j2b);
  } else {
    Serial.println("Transmission failed.");
  }

  delay(20); 
}
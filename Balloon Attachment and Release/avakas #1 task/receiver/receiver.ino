// Receiver - tuned for maximum range
// Wiring: CE=7, CSN=9, MOSI=11, MISO=12, SCK=13, servo=6
/*
  If you're in the US:
  1. keep the channel at 83 or below to stay inside the 2.4 GHz unlicensed band
  2. check that your amplified module and antenna are within the allowed power.
*/

#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include <Servo.h>

const uint8_t CE_PIN = 7;
const uint8_t CSN_PIN = 9;
const uint8_t SERVO_PIN = 6;

// Radio settings: must match the transmitter
const byte address[6] = "NODE1";
const uint8_t RF_CHANNEL = 76;               // 2476 MHz

const int ANGLE_OFF = 45;
const int ANGLE_ON = 180;

RF24 radio(CE_PIN, CSN_PIN);
Servo servo;

int currentAngle = ANGLE_OFF;

void halt(const __FlashStringHelper *message) {
  Serial.println(message);
  while (true) {}
}

void setup() {
  Serial.begin(115200);
  servo.attach(SERVO_PIN);
  servo.write(currentAngle);

  if (!radio.begin()) halt(F("nRF24L01 not responding"));
  if (!radio.setDataRate(RF24_250KBPS)) halt(F("250 kbps not supported"));

  radio.setPALevel(RF24_PA_LOW);             // the ACK has to travel the same distance back
  radio.setChannel(RF_CHANNEL);
  radio.setCRCLength(RF24_CRC_16);
  radio.setPayloadSize(sizeof(uint8_t));
  radio.setAutoAck(true);
  radio.openReadingPipe(1, address);
  radio.startListening();
}

void loop() {
  if (!radio.available()) return;

  uint8_t state;
  radio.read(&state, sizeof(state));
  if (state > 1) return;                     // ignore unexpected values

  int target = state ? ANGLE_ON : ANGLE_OFF;
  if (target != currentAngle) {              // act and print only on a change
    currentAngle = target;
    servo.write(currentAngle);
    Serial.print(F("State: "));
    Serial.print(state);
    Serial.print(F("  Angle: "));
    Serial.println(currentAngle);
  }
}
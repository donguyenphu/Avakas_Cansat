// Transmitter - tuned for maximum range
// Wiring: CE=7, CSN=10, MOSI=11, MISO=12, SCK=13, button=8, fail LED=A0
/*
  If you're in the US:
  1. keep the channel at 83 or below to stay inside the 2.4 GHz unlicensed band
  2. check that your amplified module and antenna are within the allowed power.
*/

#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

const uint8_t CE_PIN = 7;
const uint8_t CSN_PIN = 10;
const uint8_t BUTTON_PIN = 8;
const uint8_t LED_FAIL = A0;
const unsigned long SEND_INTERVAL_MS = 100;  // also debounces the button

// Radio settings: must match the receiver
const byte address[6] = "NODE1";
const uint8_t RF_CHANNEL = 76;               // 2476 MHz

RF24 radio(CE_PIN, CSN_PIN);

uint8_t state = 0;
bool previousPressed = false;
unsigned long pressCount = 0, successCount = 0, failCount = 0;
unsigned long lastSend = 0;

void halt(const __FlashStringHelper *message) {
  Serial.println(message);
  digitalWrite(LED_FAIL, HIGH);
  while (true) {}
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_FAIL, OUTPUT);

  if (!radio.begin()) halt(F("nRF24L01 not responding"));
  if (!radio.setDataRate(RF24_250KBPS)) halt(F("250 kbps not supported"));  // best sensitivity

  radio.setPALevel(RF24_PA_LOW);             // full transmit power
  radio.setChannel(RF_CHANNEL);
  radio.setCRCLength(RF24_CRC_16);
  radio.setPayloadSize(sizeof(state));       // 1 byte: shortest time on air
  radio.setAutoAck(true);
  radio.setRetries(5, 15);                   // 1500 us apart, up to 15 retries (max)
  radio.openWritingPipe(address);
  radio.stopListening();

  Serial.println(F("time(s),success rate(%),success number,fail number,press number"));
}

void loop() {
  if (millis() - lastSend < SEND_INTERVAL_MS) return;
  lastSend = millis();

  bool pressed = (digitalRead(BUTTON_PIN) == LOW);
  if (pressed && !previousPressed) {
    pressCount++;
    state ^= 1;
  }
  previousPressed = pressed;

  if (radio.write(&state, sizeof(state))) {
    successCount++;
    digitalWrite(LED_FAIL, LOW);
  } else {
    failCount++;
    digitalWrite(LED_FAIL, HIGH);
  }

  float rate = 100.0 * successCount / (successCount + failCount);

  Serial.print(lastSend / 1000.0);
  Serial.print(',');
  Serial.print(rate);
  Serial.print(',');
  Serial.print(successCount);
  Serial.print(',');
  Serial.print(failCount);
  Serial.print(',');
  Serial.println(pressCount);
}
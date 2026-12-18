// transmitter code

#include <SPI.h>
#include <RF24.h>
#define IRQ 2
#define MISO 12
#define MOSI 11
#define SCK 13
#define CSN 10
#define CE 7
#define BUTTON_PIN 8
#define DELAY 50

const int LED_FAIL = A0;

const byte address[6] = "NODE1";

RF24 radio(CE, CSN);

int state = 0, pressCount = 0;

int failCount = 0, successCount = 0;

double time = 0.0;

SPIClass SPI_radio;

bool previous = false;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_FAIL, OUTPUT);
  digitalWrite(LED_FAIL, LOW);
  while (!Serial) {}

  SPI_radio.begin();

  if (!radio.begin(&SPI)) {
    Serial.println("nRF24L01 hardware parts do not work");
    while (1) {}
  }

  radio.setRetries(5, 10); // 1250 micro seconds of delay and 100 retries

  radio.setPALevel(RF24_PA_LOW);
  radio.setChannel(0); // 2400 MHz
  radio.setDataRate(RF24_1MBPS);

  radio.openWritingPipe(address);
  radio.stopListening();

  Serial.print("time(s)");
  Serial.print(",");
  Serial.print("success rate(%)");
  Serial.print(",");
  Serial.print("success number");
  Serial.print(",");
  Serial.print("fail number");
  Serial.print(",");
  Serial.println("press number");

}

void loop() {
  // put your main code here, to run repeatedly:
  
  bool current = (digitalRead(BUTTON_PIN) == LOW);


  if (current == true && previous == false) {
    pressCount++;
    state = (state + 1) % 2;
    // Serial.println("Pressed");
    
  }
  previous = current;

  int currentAngle = state * 135;

  bool success = radio.write(&currentAngle, sizeof(currentAngle));

  if (success == true) {
    // Serial.print("Successfully transmitted with angle:");
    // Serial.println(currentAngle);
    digitalWrite(LED_FAIL, LOW);
    successCount++;
  }
  else {
    // Serial.println("Failed transmission");
    digitalWrite(LED_FAIL, HIGH);
    failCount++;
  }

  float rate = double(successCount * 100.0) / (double(successCount + failCount));


  Serial.print(time);

  time += DELAY / 1000.0;

  Serial.print(",");
  Serial.print(rate, 10); // 10 significant figures
  Serial.print(",");
  Serial.print(successCount);
  Serial.print(",");
  Serial.print(failCount);
  Serial.print(",");
  Serial.println(pressCount);

  delay(DELAY);
}

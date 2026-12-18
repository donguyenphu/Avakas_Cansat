// receiver code

#include <SPI.h>
#include <RF24.h>
#include <Servo.h>
#define IRQ 2
#define MISO 12
#define MOSI 11
#define SCK 13
#define CSN 10
#define CE 7
#define SERVO_PIN 8

RF24 radio(CE, CSN);

SPIClass SPI_radio;

const byte address[6] = "NODE1";

Servo servo;

const int initial_angle = 45;

int current_angle = 45;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  servo.attach(SERVO_PIN);
  servo.write(initial_angle);
  while (!Serial) {}

  SPI_radio.begin();

  if (!radio.begin(&SPI_radio)) {
    Serial.println("nRF24L01 hardware parts do not work");
    while (1) {}
  }

  radio.setDataRate(RF24_1MBPS);
  radio.setPALevel(RF24_PA_LOW);
  radio.setChannel(0); // 2400 MHz

  radio.openReadingPipe(1, address);
  radio.startListening();
}

void loop() {
  // put your main code here, to run repeatedly:

  if (radio.available()) {
      int receivedData;

      radio.read(&receivedData, sizeof(receivedData));

      current_angle = initial_angle + receivedData;

      servo.write(current_angle);
      Serial.print("Current Angle:");
      Serial.println(servo.read());

  }

}

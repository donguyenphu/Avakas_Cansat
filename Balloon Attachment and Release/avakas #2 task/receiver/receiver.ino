// receiver code

#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include <Servo.h>
#define IRQ 2
#define MISO 12
#define MOSI 11
#define SCK 13
#define CSN 9
#define CE 7
#define SERVO_PIN 6

RF24 radio(CE, CSN);

Servo servo;

const byte address[6] = "NODE1";

const int initial_angle = 45;

const int angle_coefficient = 3 * 45;

int current_angle = 45;

void setServoAngle(int angle, Servo servo) {
    angle = constrain(angle, -90, 90);
    servo.write(angle + 90);
}

void setup() {
  Serial.begin(115200);
  servo.attach(SERVO_PIN);
  servo.write(initial_angle);
  while (!Serial) {}

  if (!radio.begin()) {
    Serial.println("nRF24L01 hardware parts do not work");
    while (1) {}
  }

  radio.setDataRate(RF24_250KBPS); // best sensivity -> most stable
  radio.setPALevel(RF24_PA_LOW);
  radio.setChannel(76); // 2476 MHz (channel 0 - near CH1 - used by Wifi - might affect the stability of the connection)
  radio.setAutoAck(true); 
  radio.openReadingPipe(1, address); // pipe 0 collides with auto-ack (2-5 share first 4 byte addess with 1, only the fifth differs)
  radio.startListening();
}

void loop() {
  // Because the transmitted data are only 0 - 1 -> only 1 byte (fixed size) -> No need for dynamic payload + flush to prevent corrupted data
  if (radio.available()) {
      int received_data;

      radio.read(&received_data, sizeof(received_data));

      current_angle = received_data * angle_coefficient + 45;

      servo.write(current_angle);
      Serial.print("State: ");
      Serial.println(received_data);
      Serial.print("Coefficient: ");
      Serial.println(angle_coefficient);
      Serial.print("Current Angle:");
      Serial.println(servo.read());

  }

}
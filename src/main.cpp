#include <Arduino.h>
#include <MFRC522.h>
#include <SPI.h>
#include <ESP32Servo.h>



#define RST_PIN 27
#define SS_PIN  5
#define SERVO_PIN 13
#define GREEN_LED 26
#define RED_LED   25
#define BUZZER    33


MFRC522 rfid(SS_PIN, RST_PIN);
Servo lockServo;

byte authorizedUID[] = {0xF4, 0x34, 0x1F, 0x07};

void setup() {
   Serial.begin(115200); //start serial communication at 115200 baud rate
  SPI.begin(); //start spi communication
  rfid.PCD_Init(); //wake up/initialize the MFRC522

   lockServo.attach(SERVO_PIN); // assign the servo to the specified pin
  pinMode(GREEN_LED, OUTPUT); // set the green LED pin as an output
  pinMode(RED_LED, OUTPUT); // set the red LED pin as an output
  pinMode(BUZZER, OUTPUT); // set the buzzer pin as an output

  lockServo.write(0); // move servo to 0 degrees (locked position)
  Serial.println("Ready - scan card"); // print a message to the serial monitor so its running and waiting for a card to be scanned
}

bool checkUID() {
  if (rfid.uid.size != sizeof(authorizedUID)) return false; // check if the size of the scanned UID matches the size of the authorized UID
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] != authorizedUID[i]) return false;
    // check if each byte of the scanned UID matches the corresponding byte of the authorized UID
  }
  return true;
}

void unlock() {
  Serial.println("Access granted!");
  digitalWrite(GREEN_LED, HIGH);
  lockServo.write(180);
  delay(3000);
  lockServo.write(0);
  digitalWrite(GREEN_LED, LOW);
}

void denied() {
  Serial.println("Access denied!");
  digitalWrite(RED_LED, HIGH);
  digitalWrite(BUZZER, HIGH);
  delay(1000);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial())
    return;

  if (checkUID()) {
    unlock();
  } else {
    denied();
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}


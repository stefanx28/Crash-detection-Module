#include <Wire.h>

const int buttonPin = 2; 
int lastButtonState = HIGH;
const int SLAVE_ADDR = 0x08;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP); 
  Wire.begin(SLAVE_ADDR);
  Wire.onRequest(requestEvent); 

  Serial.begin(9600);
  Serial.println("Button I2C Slave ready");
}

void loop() {
  int buttonState = digitalRead(buttonPin);

  if (buttonState != lastButtonState) {
    Serial.print("Button state: ");
    Serial.println(buttonState == LOW ? "PRESSED" : "RELEASED");
    lastButtonState = buttonState;
  }

  delay(50);
}

void requestEvent() {
  int buttonState = digitalRead(buttonPin);
  Wire.write(buttonState == LOW ? 1 : 0);
}

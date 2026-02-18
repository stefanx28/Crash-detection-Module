#include <Wire.h>
#include <Servo.h>

const int trigPin  = 9;
const int echoPin  = 10;
const int servoPin = 6;

const float MIN_DISTANCE = 5.0;  
const float MAX_DISTANCE = 30.0;  
 
Servo myServo;

volatile bool timerFlag = false;

long duration = 0;
float distanceCm = 0.0;

bool brakeFromButton = false;
 
void setupTimer2() {
  cli();

  TCCR2A = 0;
  TCCR2B = 0;
  TCNT2  = 0;

 
  OCR2A = 156;

  TCCR2A |= (1 << WGM21);  
  TCCR2B |= (1 << CS22) | (1 << CS21) | (1 << CS20);  
  TIMSK2 |= (1 << OCIE2A); 

  sei();
}

 
ISR(TIMER2_COMPA_vect) {
  timerFlag = true;
}

 
void setup() {
  Serial.begin(9600);
  Wire.begin();  

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  myServo.attach(servoPin);
  myServo.write(0); 

  setupTimer2();

  Serial.println("MASTER READY");
  Serial.println("Polling I2C button + ultrasonic");
  Serial.println("--------------------------------");
}

 
void readUltrasonic() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH, 25000);  

  if (duration > 0) {
    distanceCm = duration * 0.0343 / 2;
  } else {
    distanceCm = 0;
  }
}

 
void readI2CButton() {
  Wire.requestFrom(0x08, 1);

  if (Wire.available()) {
    brakeFromButton = (Wire.read() == 1);
  }
}
 
void updateServo() {
  if (brakeFromButton) {
    myServo.write(180);
    Serial.println("BRAKE: BUTTON");
    return;
  }

  if (distanceCm > 0 && distanceCm <= MIN_DISTANCE) {
    myServo.write(180);
    Serial.println("BRAKE: DISTANCE");
  }
  else if (distanceCm >= MAX_DISTANCE) {
    myServo.write(0);
  }
  else if (distanceCm > 0) {
    int angle = map(distanceCm, MAX_DISTANCE, MIN_DISTANCE, 0, 180);
    myServo.write(angle);
  }
}


void loop() {
  if (timerFlag) {
    timerFlag = false;

    readUltrasonic();
    readI2CButton();
    updateServo();

    Serial.print("Distance: ");
    Serial.print(distanceCm, 1);
    Serial.print(" cm | Button: ");
    Serial.println(brakeFromButton ? "PRESSED" : "RELEASED");
  }
}

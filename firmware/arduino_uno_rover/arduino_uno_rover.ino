#include <SoftwareSerial.h>
#include <LiquidCrystal.h>

SoftwareSerial espSerial(2, 3); // Pin 2 RX <- NodeMCU D6
LiquidCrystal lcd(A0, A1, A2, A3, A4, A5);

const int ena = 5;   // PWM Speed Left (ENA jumper cap removed)
const int enb = 6;   // PWM Speed Right (ENB jumper cap removed)
const int in1 = 7;
const int in2 = 8;
const int in3 = 9;
const int in4 = 10;

int motorSpeed = 168; // Default ~66% PWM speed (0-255)

void setup() {
  pinMode(ena, OUTPUT);
  pinMode(enb, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  stopMotors();

  Serial.begin(9600);
  espSerial.begin(9600);

  lcd.begin(16, 2);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("VOICE BOT READY ");
  lcd.setCursor(0, 1);
  lcd.print("PWM SPEED: 168  ");
}

void loop() {
  if (espSerial.available() > 0) {
    processIncoming(espSerial);
  }
  if (Serial.available() > 0) {
    processIncoming(Serial);
  }
}

void processIncoming(Stream &port) {
  char cmd = toupper(port.read());
  if (cmd == '\n' || cmd == '\r' || cmd == ' ') return;

  if (cmd == 'V') {
    int newSpeed = port.parseInt();
    motorSpeed = constrain(newSpeed, 0, 255);
    analogWrite(ena, motorSpeed);
    analogWrite(enb, motorSpeed);

    lcd.setCursor(0, 1);
    lcd.print("PWM SPEED:      ");
    lcd.setCursor(11, 1);
    lcd.print(motorSpeed);
    return;
  }

  switch (cmd) {
    case 'F':
      analogWrite(ena, motorSpeed);
      analogWrite(enb, motorSpeed);
      digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
      digitalWrite(in3, HIGH); digitalWrite(in4, LOW);
      lcd.setCursor(0, 0); lcd.print("MOVING FORWARD  ");
      break;

    case 'B':
      analogWrite(ena, motorSpeed);
      analogWrite(enb, motorSpeed);
      digitalWrite(in1, LOW);  digitalWrite(in2, HIGH);
      digitalWrite(in3, LOW);  digitalWrite(in4, HIGH);
      lcd.setCursor(0, 0); lcd.print("MOVING BACKWARD ");
      break;

    case 'L':
      analogWrite(ena, motorSpeed);
      analogWrite(enb, motorSpeed);
      digitalWrite(in1, LOW);  digitalWrite(in2, HIGH);
      digitalWrite(in3, HIGH); digitalWrite(in4, LOW);
      lcd.setCursor(0, 0); lcd.print("TURNING LEFT    ");
      break;

    case 'R':
      analogWrite(ena, motorSpeed);
      analogWrite(enb, motorSpeed);
      digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
      digitalWrite(in3, LOW);  digitalWrite(in4, HIGH);
      lcd.setCursor(0, 0); lcd.print("TURNING RIGHT   ");
      break;

    case 'S':
      stopMotors();
      lcd.setCursor(0, 0); lcd.print("STOPPED [IDLE]  ");
      break;
  }
}

void stopMotors() {
  analogWrite(ena, 0);
  analogWrite(enb, 0);
  digitalWrite(in1, LOW); digitalWrite(in2, LOW);
  digitalWrite(in3, LOW); digitalWrite(in4, LOW);
}
#include <Servo.h>

Servo esc;
const int escPin = 9;
int targetPwm = 1000;

void setup() {
  // ハードウェアシリアル（0番・1番ピン）を開始
  // ※ESP8266からの通信速度（今回は9600）に合わせる
  Serial.begin(9600);
  
  esc.attach(escPin, 1000, 2000);
  esc.writeMicroseconds(1000);
  delay(2000);
}

void loop() {
  if (Serial.available() > 0) {
    int pwmVal = Serial.parseInt();
    
    while (Serial.available() > 0) {
      Serial.read();
    }

    if (pwmVal >= 1000 && pwmVal <= 2000) {
      targetPwm = pwmVal;
    }
  }

  esc.writeMicroseconds(targetPwm);
  delay(15);
}
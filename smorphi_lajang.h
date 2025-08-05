#ifndef SMORPHI_LAJANG_H
#define SMORPHI_LAJANG_H

#include <Arduino.h>

// Pin untuk L298N (2 modul)
#define IN1_LF 14
#define IN2_LF 27
#define ENA_LF 12

#define IN1_RF 25
#define IN2_RF 26
#define ENA_RF 33

#define IN1_LR 21
#define IN2_LR 22
#define ENA_LR 23

#define IN1_RR 19
#define IN2_RR 18
#define ENA_RR 5

class Smorphi {
  public:
    void begin() {
      // Set pin sebagai output
      pinMode(IN1_LF, OUTPUT); pinMode(IN2_LF, OUTPUT); pinMode(ENA_LF, OUTPUT);
      pinMode(IN1_RF, OUTPUT); pinMode(IN2_RF, OUTPUT); pinMode(ENA_RF, OUTPUT);
      pinMode(IN1_LR, OUTPUT); pinMode(IN2_LR, OUTPUT); pinMode(ENA_LR, OUTPUT);
      pinMode(IN1_RR, OUTPUT); pinMode(IN2_RR, OUTPUT); pinMode(ENA_RR, OUTPUT);

      stop();
    }

    void driveMotor(int in1, int in2, int en, bool dir, int speed) {
      digitalWrite(in1, dir ? HIGH : LOW);
      digitalWrite(in2, dir ? LOW : HIGH);
      analogWrite(en, speed);
    }

    void driveForward(int speed) {
      // Maju dengan konfigurasi omniwheel
      driveMotor(IN1_LF, IN2_LF, ENA_LF, true, speed);
      driveMotor(IN1_RF, IN2_RF, ENA_RF, true, speed);
      driveMotor(IN1_LR, IN2_LR, ENA_LR, true, speed);
      driveMotor(IN1_RR, IN2_RR, ENA_RR, true, speed);
    }

    void driveBackward(int speed) {
      driveMotor(IN1_LF, IN2_LF, ENA_LF, false, speed);
      driveMotor(IN1_RF, IN2_RF, ENA_RF, false, speed);
      driveMotor(IN1_LR, IN2_LR, ENA_LR, false, speed);
      driveMotor(IN1_RR, IN2_RR, ENA_RR, false, speed);
    }

    void driveLeft(int speed) {
      // Gerakan ke kiri (omniwheel)
      driveMotor(IN1_LF, IN2_LF, ENA_LF, false, speed);
      driveMotor(IN1_RF, IN2_RF, ENA_RF, true, speed);
      driveMotor(IN1_LR, IN2_LR, ENA_LR, true, speed);
      driveMotor(IN1_RR, IN2_RR, ENA_RR, false, speed);
    }

    void driveRight(int speed) {
      driveMotor(IN1_LF, IN2_LF, ENA_LF, true, speed);
      driveMotor(IN1_RF, IN2_RF, ENA_RF, false, speed);
      driveMotor(IN1_LR, IN2_LR, ENA_LR, false, speed);
      driveMotor(IN1_RR, IN2_RR, ENA_RR, true, speed);
    }

    void rotateCW(int speed) {
      driveMotor(IN1_LF, IN2_LF, ENA_LF, true, speed);
      driveMotor(IN1_RF, IN2_RF, ENA_RF, false, speed);
      driveMotor(IN1_LR, IN2_LR, ENA_LR, true, speed);
      driveMotor(IN1_RR, IN2_RR, ENA_RR, false, speed);
    }

    void rotateCCW(int speed) {
      driveMotor(IN1_LF, IN2_LF, ENA_LF, false, speed);
      driveMotor(IN1_RF, IN2_RF, ENA_RF, true, speed);
      driveMotor(IN1_LR, IN2_LR, ENA_LR, false, speed);
      driveMotor(IN1_RR, IN2_RR, ENA_RR, true, speed);
    }

    void stop() {
      analogWrite(ENA_LF, 0); analogWrite(ENA_RF, 0);
      analogWrite(ENA_LR, 0); analogWrite(ENA_RR, 0);
      digitalWrite(IN1_LF, 0); digitalWrite(IN2_LF, 0);
      digitalWrite(IN1_RF, 0); digitalWrite(IN2_RF, 0);
      digitalWrite(IN1_LR, 0); digitalWrite(IN2_LR, 0);
      digitalWrite(IN1_RR, 0); digitalWrite(IN2_RR, 0);
    }
};

#endif
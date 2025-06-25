#include "Arduino.h"
#include "aci_sensoru.h"
#include "imu.h"

#ifndef kumanda_h
#define kumanda_h

int readChannel(int channelInput, int minLimit, int maxLimit, int defaultValue) {
    int ch = pulseIn(channelInput, HIGH, 30000);
    if (ch < 100) return defaultValue;
    return map(ch, 1000, 2000, minLimit, maxLimit);
}

bool readSwitch(byte channelInput, bool defaultValue) {
    int intDefaultValue = (defaultValue) ? 100 : 0;
    int ch = readChannel(channelInput, 0, 100, intDefaultValue);
    return (ch > 50);
}

void Role(uint8_t role1) {
    digitalWrite(role1, HIGH);
    delay(1000);
    digitalWrite(role1, LOW);
    
}

void Dumenleme(int ch1Value, uint8_t dumenyon1, uint8_t dumenyon2, uint8_t dumenPwm1, uint8_t dumenPwm2) {
  aci_alma2();

    if (ch1Value > 140 && derece < 40) {
        digitalWrite(dumenyon1, LOW);
        digitalWrite(dumenyon2, HIGH);
        analogWrite(dumenPwm1, 220);
        analogWrite(dumenPwm2, 220);
    } else if (ch1Value < 80 && derece > -40) {
        digitalWrite(dumenyon1, HIGH);
        digitalWrite(dumenyon2, LOW);
        analogWrite(dumenPwm1, 220);
        analogWrite(dumenPwm2, 220);
    } else {
        digitalWrite(dumenyon1, LOW);
        digitalWrite(dumenyon2, LOW);
        analogWrite(dumenPwm1, 0);
        analogWrite(dumenPwm2, 0);
    }
}

void yazdir(int ileri, int ch3Value, bool ch7Value, bool ch10Value, int ch1Value, int derece, int pc_aci, int imuaci ) {
    Serial.print("  ileri = ");
    Serial.print(ileri);
    Serial.print("   hiz = ");
    Serial.print(ch3Value);
    Serial.print("  vites = ");
    Serial.print(ch7Value);
    Serial.print("  otonom = ");
    Serial.print(ch10Value);
    Serial.print("   yon = ");
    Serial.print(ch1Value);
    Serial.print("   derece = ");
    Serial.print(derece);
   //Serial.print("   mesafe = ");
    //Serial.print(position);
    Serial.print("  Girilen Aci:  ");
    Serial.print(pc_aci);
    Serial.print("IMU Açısı: ");
    Serial.println(imuaci);
}

void kanal(int& ch1Value, int& ch3Value, bool& ch7Value, bool& ch10Value, int CH1, int CH3, int CH7, int CH10) {
    ch1Value = readChannel(CH1, 0, 255, 0);
    ch3Value = readChannel(CH3, 0, 255, 0);
    ch7Value = readSwitch(CH7, true);
    ch10Value = readSwitch(CH10, true);
}

void tahrik(bool ch7Value, bool ch10Value, int ch3Value, uint8_t tahrikPwm, uint8_t role1, int& ileri) {
    if (ch7Value == 0 && ch10Value == 0) {
        if (ileri == 0) {
            Role(role1);
            ileri = 1;
        }
        if (ch3Value < 200) {
            analogWrite(tahrikPwm, 0);
        } else if (ch3Value > 200) {
            analogWrite(tahrikPwm, 117);
        }
    } else if (ch7Value == 1 && ch10Value == 0) {
        if (ileri == 1) {
            Role(role1);
            ileri = 0;
        }
        if (ch3Value > 80) {
            analogWrite(tahrikPwm, 0);
        } else if (ch3Value < 80) {
            analogWrite(tahrikPwm, 117);
        }
    } else {
        analogWrite(tahrikPwm, 0);
    }
}

#endif
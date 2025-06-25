#include "Arduino.h"

#ifndef otonom_h
#define otonom_h

// Gerekli değişkenleri global tanımlıyoruz
unsigned long sagBaslamaZamani_1500 = 0;
bool sagDonusBitti_1500 = false;
bool ileriGit_1500 = false;

unsigned long sagBaslamaZamani_1600 = 0;
bool sagDonusBitti_1600 = false;
bool ileriGit_1600 = false;

int hedef;

void otonom(int tahrikPwm, int dumenPwm1, int dumenPwm2, int dumenyon1, int dumenyon2, int pc_aci) {
  aci_alma2();  // derece okunur

  if (pc_aci == 100) {  // durdurma komutu
    analogWrite(tahrikPwm, 0);
    analogWrite(dumenPwm1, 0);
    analogWrite(dumenPwm2, 0);
    digitalWrite(dumenyon1, LOW);
    digitalWrite(dumenyon2, LOW);
    sagDonusBitti_1500 = false;       
    ileriGit_1500 = false;
    sagDonusBitti_1600 = false;
    ileriGit_1600 = false;
  }

  else if (pc_aci == 1500) {  // özel sağa dönme komutu

    if (!sagDonusBitti_1500) {
      if (derece > -30) {
        // sağa dön
        analogWrite(tahrikPwm, 118);
        digitalWrite(dumenyon1, HIGH);
        digitalWrite(dumenyon2, LOW);
        analogWrite(dumenPwm1, 220);
        analogWrite(dumenPwm2, 220);
      } 
      else {
        // 30 dereceye ulaştı
        analogWrite(dumenPwm1, 0);
        analogWrite(dumenPwm2, 0);
        digitalWrite(dumenyon1, LOW);
        digitalWrite(dumenyon2, LOW);
        sagBaslamaZamani_1500 = millis();  // zamanlayıcıyı başlat
        ileriGit_1500 = true;
        sagDonusBitti_1500 = true;
      }
    }

    else if (ileriGit_1500 && millis() - sagBaslamaZamani_1500 <= 2000) {  //pythondan belirtilen süre
      // 10 saniye düz git
      analogWrite(tahrikPwm, 118);
    }

    else if (ileriGit_1500 && millis() - sagBaslamaZamani_1500 > 2000) {  //pythondan belirtilen süre
      // 10 saniye dolunca durdur
      analogWrite(tahrikPwm, 0);
      ileriGit_1500 = false;
      sagDonusBitti_1500 = false;
      Serial.println(6000);       // komutun sonlandığına dair python a gönderilen değer
    }
  }

  else if (pc_aci == 1600) {    //özel sola dönme komutu 

    if (!sagDonusBitti_1600) {
      if (derece < 30) {
        // sağa dön
        analogWrite(tahrikPwm, 118);
        digitalWrite(dumenyon1, LOW);
        digitalWrite(dumenyon2, HIGH);
        analogWrite(dumenPwm1, 220);
        analogWrite(dumenPwm2, 220);
      } 
      else {
        // 30 dereceye ulaştı
        analogWrite(dumenPwm1, 0);
        analogWrite(dumenPwm2, 0);
        digitalWrite(dumenyon1, LOW);
        digitalWrite(dumenyon2, LOW);
        sagBaslamaZamani_1600 = millis();  // zamanlayıcıyı başlat
        ileriGit_1600 = true;
        sagDonusBitti_1600 = true;
      }
    }

    else if (ileriGit_1600 && millis() - sagBaslamaZamani_1600 <= 2000) {  //pythondan belirtilen süre
      // 10 saniye düz git
      analogWrite(tahrikPwm, 118);
    }

    else if (ileriGit_1600 && millis() - sagBaslamaZamani_1600 > 2000) {  //pythondan belirtilen süre
      // 10 saniye dolunca durdur
      analogWrite(tahrikPwm, 0);
      ileriGit_1600 = false;
      sagDonusBitti_1600 = false;
      Serial.println(6000);        // komutun sonlandığına dair python a gönderilen değer
    }
  }

  else {  // otonom mod dümenleme ve tahrik

    hedef = pc_aci - derece;

    if (hedef < 2 && hedef > -2) {
      analogWrite(tahrikPwm, 118);
      analogWrite(dumenPwm1, 0);
      analogWrite(dumenPwm2, 0);
      digitalWrite(dumenyon1, LOW);
      digitalWrite(dumenyon2, LOW);
    } 
    else if (hedef >= 2) {
      analogWrite(tahrikPwm, 118);
      digitalWrite(dumenyon1, LOW);
      digitalWrite(dumenyon2, HIGH);
      analogWrite(dumenPwm1, 220);
      analogWrite(dumenPwm2, 220);
    } 
    else if (hedef <= -2) {
      analogWrite(tahrikPwm, 118);
      digitalWrite(dumenyon1, HIGH);
      digitalWrite(dumenyon2, LOW);
      analogWrite(dumenPwm1, 220);
      analogWrite(dumenPwm2, 220);
    }
  }
}

#endif

#include <Wire.h>
#include "aci_sensoru.h"
#include "kumanda.h"
#include "otonom.h"
#include "serial.h"
#include "imu.h"
#define ENC_A 6   
#define ENC_B 7 

volatile int32_t position = 0;

#define in1 30
#define in2 31
#include "fren.h"

#define CH3 3
#define CH7 25
#define CH1 5
#define CH10 2


//int pc_aci;
int ch1Value = 0;
int ch3Value = 0;
bool ch7Value = false;
bool ch10Value = false;

uint8_t tahrikPwm = 9;
uint8_t role1 = 12;
uint8_t dumenyon1 = 24;
uint8_t dumenyon2 = 4;
uint8_t dumenPwm1 = 10;
uint8_t dumenPwm2 = 11;
int ileri = 1;

//int derece=0;
AS5600 sensor;


void setup() {
  Serial.begin(9600);
  Serial.setTimeout(1);
  Wire.begin();
  sensor.begin();
  bno.setExtCrystalUse(true);
  bno.begin();

  pinMode(CH3, INPUT);
  pinMode(CH7, INPUT);
  pinMode(CH1, INPUT);
  pinMode(CH10, INPUT);

  pinMode(tahrikPwm, OUTPUT); 
  pinMode(role1, OUTPUT);     
  pinMode(dumenyon1, OUTPUT); 
  pinMode(dumenyon2, OUTPUT); 
  pinMode(dumenPwm1, OUTPUT); 
  pinMode(dumenPwm2, OUTPUT); 
 
   
}
void loop() {

 kanal(ch1Value, ch3Value, ch7Value, ch10Value, CH1, CH3, CH7, CH10);

if (ch10Value == 0){
  yazdir(ileri, ch3Value, ch7Value, ch10Value, ch1Value, derece, pc_aci, imuaci);
  kanal(ch1Value, ch3Value, ch7Value, ch10Value, CH1, CH3, CH7, CH10);
  aci_alma2();
  tahrik(ch7Value, ch10Value, ch3Value, tahrikPwm, role1, ileri);
  dataAl();
  Dumenleme(ch1Value, dumenyon1, dumenyon2, dumenPwm1, dumenPwm2);
  imuOku();

  }

else if(ch10Value == 1 ){
  
  if (pc_aci > 40 && pc_aci < 99) pc_aci = 40;        // \\\\\\\   otonom mod açı sınırlama
  else if (pc_aci < -40 && pc_aci > -99) pc_aci = -40;   ///////

 otonom(tahrikPwm, dumenPwm1,dumenPwm2, dumenyon1, dumenyon2,pc_aci);
// yazdir(ileri, ch3Value, ch7Value, ch10Value, ch1Value, derece, pc_aci, imuaci );
 kanal(ch1Value, ch3Value, ch7Value, ch10Value, CH1, CH3, CH7, CH10);
 dataAl();
 aci_alma2();
 imuOku();
  }
 
}  

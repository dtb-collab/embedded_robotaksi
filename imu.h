#ifndef imu_h
#define imu_h

#include "Arduino.h"
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <utility/imumaths.h>

Adafruit_BNO055 bno = Adafruit_BNO055(55, 0x28, &Wire1); 

int imuaci = 0;

void imuBaslat() {
  Wire1.begin(); 

  bno.setExtCrystalUse(true);
}

void imuOku() {
  sensors_event_t event;
  bno.getEvent(&event);
  imuaci = (int)event.orientation.x;
}

#endif

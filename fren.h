#include "Arduino.h"

#ifndef fren_h
#define fren_h

void frenle(){

 digitalWrite(in1, HIGH);
 digitalWrite(in2, LOW);
 delay(1000);

}
void frenibirak(){

 digitalWrite(in1, LOW);
 digitalWrite(in2, HIGH);
 delay(1000);

}
#endif
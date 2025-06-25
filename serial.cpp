#include "serial.h"

int pc_aci = 0;

void dataAl() {
    if (Serial.available()> 0) {
        String data1 = Serial.readStringUntil('\n');
        pc_aci = data1.toInt();
        
    }
}

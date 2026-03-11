//калибровка датчика времени
//ставит время как на вашем ПК

#include <Arduino.h>
#include <microDS3231.h>
MicroDS3231 rtc;

void setup() {
  rtc.setTime(COMPILE_TIME);
}

void loop() {
}

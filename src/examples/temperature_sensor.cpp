//пример работы с датчиком температуры

#include <Arduino.h>
#include <microDS18B20.h>
MicroDS18B20<42> sensor;
void setup() {
  Serial.begin(9600);
}
void loop() {
  // запрос температуры  
  sensor.requestTemp();
  delay(5000);
  
  // проверяем успешность чтения и выводим
  if (sensor.readTemp()) Serial.println(sensor.getTemp());
  else Serial.println("error");
}

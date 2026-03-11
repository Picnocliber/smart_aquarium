//пример использования датчика воды
//когда вода есть включаем пищалку, нет - выключаем

#include <Arduino.h>
#define sensorPin A0 //задаем пин датчика воды
void setup() {
   pinMode(9,OUTPUT);//устанавливаем режи работы пина
}
void loop() {
  int sensorValue = analogRead(sensorPin);//считываем показания
  if (sensorValue > 200) { //200-показания датчика: чем больше параметр тем выше чувствительность
    digitalWrite(9,HIGH); // включаем пищалку
  }
  else{
    digitalWrite(9,LOW); // выключаем пищалку
  }
}

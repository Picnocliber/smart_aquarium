//пример работы с датчиком потока

#include <Arduino.h>
const int watermeterPin = 2; //указываем пин к которому подключен датчик
volatile int  pulse_frequency = 0;
unsigned int  literperhour;
unsigned long currentTime, loopTime;
byte sensorInterrupt = 4; // 4-для MEGA, 0-для UNO (для watermeterPin=2)

void setup()
{ 
   pinMode(watermeterPin, INPUT);
   Serial.begin(9600); 
   attachInterrupt(sensorInterrupt, getFlow, RISING);
   currentTime = millis();
   loopTime = currentTime;
} 

void loop ()    
{
   currentTime = millis();
   if(currentTime >= (loopTime + 1000))
   {
      loopTime = currentTime;
      literperhour = (pulse_frequency * 60 / 7.5);
      pulse_frequency = 0;
      Serial.print(literperhour, DEC);
      Serial.println(" Liter/hour");
   }
}
void getFlow ()
{ 
   pulse_frequency++;
}

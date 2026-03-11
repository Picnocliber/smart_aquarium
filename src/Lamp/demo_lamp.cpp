//демонстрационна версия представленная на защите проекта "умная лампа"
//смысл кода: управление лампой с пульта(инфрокрасный сигнал)
/*возможности: 
    -вкл/выкл Красный Синий Зеленый Белый
    -регулировка яркости
*/


/* считывание кода кнопки

#include <IRremote.h>
#define IR_RECEIVE_PIN 2

void setup() {
  Serial.begin(9600); //запуск монитор порта
  IrReceiver.begin(IR_RECEIVE_PIN); //начало работы с датчиком
}

void loop() {
  if ( IrReceiver.decode()) { // если данные пришли
    Serial.println(IrReceiver.decodedIRData.decodedRawData); // печатаем данные   
    IrReceiver.resume(); // принимаем следующую команду
  }

}

*/
#include <Arduino.h>
#include <IRremote.h>

#define IR_RECEIVE_PIN 2  //пин ir датчика
#define R 3
#define G 4
#define B 5
#define W 6

//шим
int red=0;
int green=0;
int blue=0;
int white=0;

//флаг
int red_f=0;
int green_f=0;
int blue_f=0;
int white_f=0;

//шаг изменения яркости
int stp=16;

void setup() {
  Serial.begin(9600); //запуск монитор порта
  IrReceiver.begin(IR_RECEIVE_PIN); //начало работы с датчиком
  on_off();
}

void loop() {
  if ( IrReceiver.decode())  // если данные пришли
  {
    unsigned long button = IrReceiver.decodedIRData.decodedRawData;  //считываем данные
    switch(button)    //то же что if
    {
      case 3960729344:  //FADE
        red=0;
        green=0;
        blue=0;
        white=0;
        on_off();
      break;
      
      case 3893882624:  //SMOOTH
        red=255;
        green=255;
        blue=255;
        white=255;
        on_off();
      break;
      
      case 4244827904:  //OFF         //пришел код такой -> выполняем то-то
        analogWrite(R, 0);
        analogWrite(G, 0);
        analogWrite(B, 0);
        analogWrite(W, 0);
        break;                        //прерываем switch т к нам нужно считать новые показания

      case 4228116224:  //ON
        on_off();
        red_f=1;
        green_f=1;
        blue_f=1;
        white_f=1;
        break;

      case 4211404544:  //Red
        red_f=1;
        green_f=0;
        blue_f=0;
        white_f=0;
        break;

      case 4194692864:  //Green
        green_f=1;
        red_f=0;
        blue_f=0;
        white_f=0;
        break;

      case 4177981184:  //Blue
        blue_f=1;
        red_f=0;
        green_f=0;
        white_f=0;
        break;

      case 4161269504:  //White
        white_f=1;
        red_f=0;
        green_f=0;
        blue_f=0;
        break;

      case 4278251264:  //Brightness up
        if (red_f==1) red=red+stp;
        if (green_f==1) green=green+stp;
        if (blue_f==1) blue=blue+stp;
        if (white_f==1) white=white+stp;
        if (red>255) red=255;
        if (green>255) green=255;
        if (blue>255) blue=255;
        if (white>255) white=255;
        on_off();
        break;

      case 4261539584:  //Brightness down
        if (red_f==1) red=red-stp;
        if (green_f==1) green=green-stp;
        if (blue_f==1) blue=blue-stp;
        if (white_f==1) white=white-stp;
        if (red<0) red=0;
        if (green<0) green=0;
        if (blue<0) blue=0;
        if (white<0) white=0;
        on_off();
        break;
    }
    
    IrReceiver.resume(); // принимаем следующую команду
  }
}

void on_off()
{
  analogWrite(R, red);
  analogWrite(G, green);
  analogWrite(B, blue);
  analogWrite(W, white);
}

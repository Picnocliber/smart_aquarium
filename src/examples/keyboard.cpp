//работа с клавиатурой
//суть программы: при нажатии клавиши вывод температуры с датчика

#include <Arduino.h>
#include <Keypad.h>
#include <microDS18B20.h>

MicroDS18B20<50> sensor;

// размеры клавиатуры
const byte numRows= 5; // количество строк
const byte numCols= 4; // количество столбцов

char keymap[numRows][numCols]= 
{
  {'A','B','#','*'},
  {'1','2','3','U'},
  {'4','5','6','D'},
  {'7','8','9','C'},
  {'L','0','R','E'}
};

byte colPins[numCols] = {39, 37, 35, 33};    // пины для столбцов
byte rowPins[numRows] = {23, 25, 27, 29, 31};  // пины для строк

Keypad myKeypad= Keypad(makeKeymap(keymap), rowPins, colPins, numRows, numCols); // создаем объект myKeypad который является нашей клавиатурой

void setup() {
   Serial.begin(9600);
}

void loop() {
   char key = myKeypad.getKey();
   if (key == 'A'){
     sensor.requestTemp(); // запускаем процесс измерения температуры
     delay(1000);
     if(sensor.readTemp()) {
        Serial.println(sensor.getTemp());
     } 
     else {
        Serial.println("error");
     }
     delay(2000);
   }
}

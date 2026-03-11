#include <Arduino.h>
#include <Keypad.h>
#include <Adafruit_GFX.h>       // include Adafruit graphics library
#include <Adafruit_ILI9341.h>   // include Adafruit ILI9341 TFT library
#include "Adafruit_ILI9341_Menu.h"
#include "FontsRus/Bahamas6.h"
#include "FontsRus/Bahamas8.h"
#include "FontsRus/Cooper10.h"
#include "FontsRus/Bahamas14.h"
#include "FontsRus/times14.h"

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

#define TFT_CS    49      // TFT CS  pin is connected to arduino pin 8
#define TFT_RST   48      // TFT RST pin is connected to arduino pin 9
#define TFT_DC    53     // TFT DC  pin is connected to arduino pin 10

Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_RST); // иницилизация дисплея

// переменные которые уже заданы в отдельных кодах с датчиками
int getTimeString_ = 1212 ;  // готовая строка с временем
int getDateString_ = 1212;  // готовая строка с датой
int getTemp_  = 26;        // температура в данный момент
int tdsSensor = 90;       // концентрация примесей в данный момент
int literperhour = 984;    // скорость потока в данный момент

// переменные которые ранее не заданы
String state = "все хорошо";               // общее состояние аквариума в данный момент (все хорошо или есть какие либо значимые уведомления) выводится на главном экране
String reminder = "Поменять угольный наполнитель";            // суть напоминания используется в разделе напоминания
int frequency_reminder = 14;  // частота напоминания в днях используется в разделе напоминания
String date_reminder = "01.01.2000";       // дата напоминания формируется из частоты и даты последнего выполнения напоминания(дата + частота) используется в разделе напоминания 
int date_last_reminder;     // дата последнего выполнения напоминания используется в разделе напоминания 
int day_left = 5;               // количество дней оставшихся до наступления дня напоминания если становится отрицательным то меняется на количество дней прошедших с момента напоминания используется в разделе напоминания 
bool on_off;                // показание по оборудованию если 0 то выключено если 1 то включено использется в разделе показатели датчиков и оборудования в подразделе оборудование

// и еще куча переменных а именно
      // переменные находящиеся в разделе настройки и обозначающие заданные параметры
      int temp = 27; //температура которую поддерживает нагреватель
      int potokSpeed = 1000; //скорость потока которую поддерживает фильтр
      // частота напоминания для каждого вида уведомлений в разделе уведомления

void setup() {
   Serial.begin(9600);
   tft.begin();                      // начинаем работу с дисплеем
   tft.setRotation(1);               // переводим дисплей в альбомную ориентацию
   tft.fillScreen(ILI9341_BLACK);    // заливаем экран черным
   tft.setTextColor(ILI9341_WHITE);  // устанавливаем цвет текста белым
   tft.setFont(&Bahamas8pt8b);   // выбор шрифта 

   // экран блокировки
   tft.setCursor(0, 60);           // ставим курсор
   tft.setTextSize(6);            // устанавливаем размер текста
   tft.print(getTimeString_);   // выводим  строку с временем
   tft.setCursor(0, 120);
   tft.setTextSize(4);            // устанавливаем размер текста
   tft.print(getDateString_);   // выводим  строку с датой
   tft.setCursor(0, 160);
   tft.setTextSize(2);            // устанавливаем размер текста
   tft.print(state);              // выводим состояние аквариума
   delay(5000);                   // ждем 5 секунд

   // главный экран   
   tft.fillScreen(ILI9341_BLACK); // заливаем экран черным
   tft.setCursor(10, 30);         
   tft.setTextSize(1);            
   tft.print("Уведомления и напоминания");     
   tft.setCursor(10, 50);        
   tft.print("Показатели датчиков и оборудования");   
   tft.setCursor(10, 70);        
   tft.print("Настройки");        
   delay(5000);                   // ждем 5 секунд

   // раздел уведомления и напоминания
   tft.fillScreen(ILI9341_BLACK);
   tft.setFont(&Bahamas14pt8b);
   tft.setTextSize(1);
   tft.setCursor(0, 30);                     // ставим курсор
   tft.print("Уведомления и напоминания:");  // выводим  
   tft.setFont(&Bahamas6pt8b);
   tft.setTextSize(1); 
   tft.setCursor(20, 60);
   tft.print(reminder + " каждые " + String(frequency_reminder) + " дней");
   tft.setCursor(20, 80);
   tft.print("ближайшая замена: " + date_reminder + " (осталось " + String(day_left) + " дней)");
   delay(5000);

   //раздел показатели датчиков и оборудования
   tft.fillScreen(ILI9341_BLACK);
   tft.setFont(&Cooper10pt8b);
   tft.setTextSize(1);
   tft.setCursor(0, 30);   
   tft.print("Показатели датчиков и оборудования:");
   tft.setFont(&Bahamas6pt8b);
   tft.setTextSize(1); 
   tft.setCursor(20, 60);
   tft.print("температура: " + String(getTemp_)+ " С");
   tft.setCursor(20, 80);
   tft.print("концентрация примесей: " + String(tdsSensor) + " мг/л");
   tft.setCursor(20, 100);
   tft.print("скорость потока: " + String(literperhour) + "л/час");
   tft.setCursor(20, 120);
   tft.print("нагреватель: включен");
   tft.setCursor(20, 140);
   tft.print("фильтр: включен");
   delay(5000);

   //раздел настройки
   tft.fillScreen(ILI9341_BLACK);
   tft.setTextSize(2);
   tft.setCursor(0, 30);   
   tft.print("Настройки:");
   tft.setTextSize(1); 
   tft.setCursor(20, 60);
   tft.print("параметры датчиков");
   tft.setCursor(20, 80);
   tft.print("общие настройки");
   delay(5000);
   
   //подраздел параметры датчиков
   tft.fillScreen(ILI9341_BLACK);
   tft.setFont(&Bahamas6pt8b);
   tft.setTextSize(2);
   tft.setCursor(0, 30);   
   tft.print("Параметры датчиков:");
   tft.setTextSize(1); 
   tft.setCursor(20, 60);
   tft.print("поддерживаемая температура: " + String(temp) + " С");
   tft.setCursor(20, 80);
   tft.print("поддерживаемая скорость потока: " + String(potokSpeed) + " л/час");
   delay(5000);

   //подраздел общие настройки
   tft.fillScreen(ILI9341_BLACK);
   tft.setFont(&Bahamas8pt8b);
   tft.setTextSize(2);
   tft.setCursor(0, 30);   
   tft.print("Общие настройки:");
   tft.setTextSize(1); 
   tft.setCursor(20, 60);
   tft.print("язык: русский");  // на будущее можно добавить английский
   tft.setCursor(20, 80);
   tft.print("звуковые сопровождения: да"); // будет ли сробатывать како-либо звуковой сигнал при уведомлениях
   tft.setCursor(20, 100);
   tft.print("громкость: 50%"); //от 1 до 100 % от максимальной громкости динамика можно сделать уровнями звук от 1 до 10 где +1 это +10%
   tft.setCursor(20, 120);
   tft.print("выкл экран после 60 с"); // время через которое выключается экран 15 30 45 60 90 120 180 300 600 не выключать
   tft.setCursor(20, 140);
   tft.print("всегда на экране: вкл"); // после указанного времени бездействия экран не выключается а переходит на главный экран
   tft.setCursor(20, 160);
   tft.print("яркость: 70%"); // аналогично громкости
   delay(5000);
}

void loop() {
  // put your main code here, to run repeatedly:
  char key = myKeypad.getKey();
  if (key) Serial.println(key);
}

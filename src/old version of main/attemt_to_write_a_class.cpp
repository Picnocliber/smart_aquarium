//попытка а точнее начало написания класса для работы с фильтром

class Filter {
  public:
     float get_temp(); // получение показателей с датчика температуры
     float get_tds();  // получение показателей с датчика TDS
     float get_flow(); // получение показателей с датчика потока
     bool get_leak();  // получение показателей с датчика протечки
     void set_heater(bool state); // включение выключение нагревателя (0 - выкл, 1 - вкл)
     void set_pump(bool state); // включение выключение помпу (0 - выкл, 1 - вкл)
     int get_key(); // получение информации о нажатой клавиши кейпада (0-0 1-1 2-2 3-3 4-4 5-5 6-6 7-7 8-8 9-9 10-F1 11-F2 12-# 13-* 14-(стрелка вверх) 15-(стрелка вниз) 16-(стрелка влево) 17-(стрелка вправо) 18-Esc 19-Ent)
     
  private:
     MicroDS18B20<42> sensor; //датчик температуры 42-пин   
}

void setup() {
  // put your setup code here, to run once:

}

void loop() {
  // put your main code here, to run repeatedly:

}

float Filter::get_temp() {
  

}




//void show_info(); // вывод параметров фильтра на экран

#pragma once
#include "esphome.h"
#include <SPI.h>
#include <ST7306_LCD.h> // Подключаем ту самую библиотеку драйвера

class ST7306CustomDisplay : public esphome::Component {
 public:
  ST7306_LCD *lcd;
  int cs_pin, dc_pin, rst_pin;

  // Конструктор, принимающий пины управления
  ST7306CustomDisplay(int cs, int dc, int rst) {
    cs_pin = cs;
    dc_pin = dc;
    rst_pin = rst;
  }

  void setup() override {
    // Инициализируем объект библиотеки
    lcd = new ST7306_LCD(cs_pin, dc_pin, rst_pin);
    
    if (!lcd->begin()) {
      ESP_LOGE("custom_st7306", "Ошибка инициализации ST7306!");
      this->mark_failed();
      return;
    }
    
    lcd->clearDisplay();
    lcd->display();
    ESP_LOGI("custom_st7306", "Дисплей ST7306 успешно запущен!");
  }

  // Метод для обновления экрана данными из Home Assistant / ESPHome
  void update_text(const std::string &line1, const std::string &line2) {
    if (this->is_failed()) return;

    lcd->clearDisplay();
    lcd->setTextSize(2);
    lcd->setTextColor(ST7306_BLACK);
    
    // Выводим первую строку
    lcd->setCursor(10, 20);
    lcd->print(line1.c_str());
    
    // Выводим вторую строку
    lcd->setCursor(10, 60);
    lcd->print(line2.c_str());
    
    // Отправляем буфер на физический экран
    lcd->display();
  }
};
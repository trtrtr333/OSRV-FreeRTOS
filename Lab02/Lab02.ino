#include <Arduino_FreeRTOS.h>
#include <task.h>
// 0: одинаковые интервалы, 1: индивидуальные
#ifndef MODE
#define MODE 1
#endif
void check(bool ok) {
  if (!ok) for (;;) {}  // Ошибка создания объекта
}
struct user_structure {
  uint8_t pin_number;
  TickType_t period;
};
// Структуры существуют всё время работы задач.
user_structure led[4] = {{8,16},{9,23},{10,31},{11,39}};
TickType_t epoch;
void blink(void* arg) {
  user_structure* p = (user_structure*)arg;
  TickType_t last = epoch;
  for (;;) {
    xTaskDelayUntil(&last, p->period);
    uint8_t n = p->pin_number;
    digitalWrite(n, !digitalRead(n));
  }
}
void setup() {
  epoch = xTaskGetTickCount();
  for (uint8_t i=0; i<4; ++i) {
    pinMode(led[i].pin_number, OUTPUT);
    if (!MODE) led[i].period = 16;
    check(xTaskCreate(blink,"L",128,&led[i],1,NULL)==pdPASS);
  }
}
void loop() {}

#include <Arduino_FreeRTOS.h>
#include <task.h>
// 0: синхронно, 1: разные интервалы
#ifndef MODE
#define MODE 1
#endif
void reportPin(uint8_t n, TickType_t tick) {
  Serial.print(tick); Serial.print(F("  D"));
  Serial.print(n); Serial.print('=');
  Serial.println(digitalRead(n));
}
void check(bool ok) {
  if (!ok) for (;;) {}  // Ошибка создания объекта
}
void signals(void*) {
  TickType_t start = xTaskGetTickCount();
  const TickType_t a = pdMS_TO_TICKS(1000);
  const TickType_t b = MODE ? pdMS_TO_TICKS(1450) : a;
  TickType_t x = a, y = b;
  for (;;) {
    // Ждём ближайший фронт, сохраняя остаток второго.
    TickType_t step = x < y ? x : y;
    xTaskDelayUntil(&start, step);
    x -= step;
    y -= step;
    taskENTER_CRITICAL();
    if (!x) digitalWrite(8, !digitalRead(8));
    if (!y) digitalWrite(9, !digitalRead(9));
    TickType_t tick = xTaskGetTickCount();
    taskEXIT_CRITICAL();
    if (!x) { reportPin(8, tick); x = a; }
    if (!y) { reportPin(9, tick); y = b; }
  }
}
void setup() {
  Serial.begin(115200);
  pinMode(8, OUTPUT);
  pinMode(9, OUTPUT);
  check(xTaskCreate(signals,"AB",192,NULL,1,NULL)==pdPASS);
}
void loop() {}

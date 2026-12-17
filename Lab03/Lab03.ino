#include <Arduino_FreeRTOS.h>
#include <task.h>
#include <util/delay.h>
// 0/1: цикл, 2/3: ОСРВ. Нечётный режим повышает A.
#ifndef MODE
#define MODE 1
#endif
void setLed(uint8_t n, uint8_t level) {
  taskENTER_CRITICAL();
  digitalWrite(n, level);
  if (Serial.availableForWrite() >= 16) {
    Serial.print(xTaskGetTickCount()); Serial.print(F("  D"));
    Serial.print(n); Serial.print('='); Serial.println(level);
  }
  taskEXIT_CRITICAL();
}
void check(bool ok) {
  if (!ok) for (;;) {}  // Ошибка создания объекта
}
uint8_t first = 8, second = 9;
void light(void* arg) {
  uint8_t pin = *(uint8_t*)arg;
  for (;;) {
    setLed(pin, !digitalRead(pin));
    // Активный цикл или переход в Blocked.
    if (MODE < 2) _delay_ms(200);
    else vTaskDelay(pdMS_TO_TICKS(200));
  }
}
void setup() {
  Serial.begin(115200);
  pinMode(8, OUTPUT);
  pinMode(9, OUTPUT);
  int p = 1 + MODE % 2;
  check(xTaskCreate(light,"A",192,&first,p,NULL)==pdPASS);
  check(xTaskCreate(light,"B",192,&second,1,NULL)==pdPASS);
}
void loop() {}

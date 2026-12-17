#include <Arduino_FreeRTOS.h>
#include <task.h>
#include <util/delay.h>
// 0: цикл, 1: vTaskDelay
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
void worker(void*) {
  for (;;) {
    setLed(8, !digitalRead(8));
    if (MODE) vTaskDelay(pdMS_TO_TICKS(500));
    else _delay_ms(500);
  }
}
// В Idle Hook нельзя ждать или блокировать задачу.
extern "C" void vApplicationIdleHook(void) {
  static TickType_t last = 0;
  TickType_t now = xTaskGetTickCount();
  if ((TickType_t)(now-last) >= pdMS_TO_TICKS(250)) {
    last = now;
    setLed(9, !digitalRead(9));
  }
}
void setup() {
  Serial.begin(115200);
  pinMode(8, OUTPUT);
  pinMode(9, OUTPUT);
  check(xTaskCreate(worker,"A",192,NULL,1,NULL)==pdPASS);
}
void loop() {}

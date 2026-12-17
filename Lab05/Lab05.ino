#include <Arduino_FreeRTOS.h>
#include <task.h>
#include <util/delay.h>
// 0: исходные приоритеты, 1: обмен после 5 включений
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
TaskHandle_t a, b;
volatile uint16_t ca = 0, cb = 0;
void taskA(void*) {
  for (;;) {
    setLed(8, HIGH); ++ca;
    if (MODE && ca == 5 && uxTaskPriorityGet(a) == 2) {
      vTaskSuspendAll();
      UBaseType_t pa = uxTaskPriorityGet(a);
      UBaseType_t pb = uxTaskPriorityGet(b);
      vTaskPrioritySet(b, pa);
      vTaskPrioritySet(a, pb);
      xTaskResumeAll();
    }
    _delay_ms(100); setLed(8, LOW); _delay_ms(100);
  }
}
void taskB(void*) {
  for (;;) {
    setLed(9, HIGH); ++cb;
    _delay_ms(100); setLed(9, LOW); _delay_ms(100);
  }
}
void setup() {
  Serial.begin(115200);
  pinMode(8, OUTPUT); pinMode(9, OUTPUT);
  check(xTaskCreate(taskA,"A",192,NULL,2,&a)==pdPASS);
  check(xTaskCreate(taskB,"B",192,NULL,1,&b)==pdPASS);
}
void loop() {}

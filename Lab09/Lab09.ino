#include <Arduino_FreeRTOS.h>
#include <task.h>
#include <semphr.h>
// 0: без защиты, 1: мьютекс на всю строку
#ifndef MODE
#define MODE 1
#endif
void check(bool ok) {
  if (!ok) for (;;) {}  // Ошибка создания объекта
}
volatile SemaphoreHandle_t lock;
char star = '*', dash = '-';
void writeLine(void* arg) {
  char c = *(char*)arg;
  for (;;) {
    if (MODE && xSemaphoreTake(lock,portMAX_DELAY)!=pdTRUE)
      continue;
    uint8_t size = c == '*' ? 21 : 20;
    for (uint8_t i=0; i<size; ++i) {
      Serial.print(c);
      if (c=='-') Serial.print(' ');
      vTaskDelay(1); // Позволяем второй задаче печатать
    }
    Serial.println();
    if (MODE) xSemaphoreGive(lock);
    vTaskDelay(4);
  }
}
void setup() {
  Serial.begin(115200);
  lock = xSemaphoreCreateMutex();
  check(lock != NULL);
  check(xTaskCreate(writeLine,"S",224,&star,1,NULL)==pdPASS);
  check(xTaskCreate(writeLine,"D",224,&dash,2,NULL)==pdPASS);
}
void loop() {}

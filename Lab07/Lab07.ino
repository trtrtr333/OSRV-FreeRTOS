#include <Arduino_FreeRTOS.h>
#include <task.h>
#include <semphr.h>
void check(bool ok) {
  if (!ok) for (;;) {}  // Ошибка создания объекта
}
StaticSemaphore_t storage;

SemaphoreHandle_t sem;
volatile uint32_t count = 0, missed = 0;
void onEdge() {
  ++count;
  BaseType_t wake = pdFALSE;
  for (uint8_t i=0; i<1; ++i)
    if (xSemaphoreGiveFromISR(sem,&wake)!=pdTRUE) ++missed;
  // Переключение при ближайшем тике, без печати в ISR.
}
void ordinary(void*) {
  for (;;) {
    Serial.println(F("It is ordinary task"));
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}
void deferred(void*) {
  for (;;) {
    if (xSemaphoreTake(sem,portMAX_DELAY)==pdTRUE) {
      taskENTER_CRITICAL();
      uint32_t snapshot = count;
      taskEXIT_CRITICAL();
      Serial.print(F("count="));
      Serial.println(snapshot);
    }
  }
}
void setup() {
  Serial.begin(115200);
  pinMode(2, INPUT_PULLUP);
  sem = xSemaphoreCreateBinaryStatic(&storage);
  check(sem != NULL);
  check(xTaskCreate(ordinary,"A",224,NULL,1,NULL)==pdPASS);
  check(xTaskCreate(deferred,"B",224,NULL,2,NULL)==pdPASS);
  attachInterrupt(digitalPinToInterrupt(2),onEdge,FALLING);
}
void loop() {}

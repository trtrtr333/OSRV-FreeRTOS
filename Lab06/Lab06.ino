#include <Arduino_FreeRTOS.h>
#include <task.h>
#include <queue.h>
void check(bool ok) {
  if (!ok) for (;;) {}  // Ошибка создания объекта
}
QueueHandle_t q;
void produce(void*) {
  uint16_t n = 0;
  for (;;) {
    ++n;
    // При заполнении ждём место, сохраняя текущее число.
    while (xQueueSendToBack(q,&n,portMAX_DELAY)!=pdPASS) {}
    vTaskDelay(pdMS_TO_TICKS(150));
  }
}
void consume(void*) {
  uint16_t value;
  for (;;) {
    if (xQueueReceive(q,&value,portMAX_DELAY)==pdPASS)
      Serial.println(value);
  }
}
void setup() {
  Serial.begin(115200);
  q = xQueueCreate(4,sizeof(uint16_t));
  check(q != NULL);
  check(xTaskCreate(produce,"TX",192,NULL,1,NULL)==pdPASS);
  check(xTaskCreate(consume,"RX",224,NULL,2,NULL)==pdPASS);
}
void loop() {}

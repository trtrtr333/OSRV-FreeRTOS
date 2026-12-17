#include "Arduino_FreeRTOS.h"
#include <cstdlib>
int pins[20];
Console Serial;
void (*edge)();
void setup();
extern "C" __attribute__((weak)) void vApplicationIdleHook(){}
static void control(void*){
  // Наивысший приоритет моделирует вход в INT0.
  for(int i=0;i<3;i++){
    vTaskDelay(24);
    if(edge) edge();
  }
  vTaskDelay(END_TICK-72);
  _exit(0);
}
int main(){
  setbuf(stdout,nullptr);
  setup();
  xTaskCreate(control,"test",4096,nullptr,4,nullptr);
  vTaskStartScheduler();
  return 1;
}

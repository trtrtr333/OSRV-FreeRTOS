#pragma once
#include <time.h>
// Измеряется только CPU-время текущего потока.
inline long long cpuNs(){
  timespec t;
  clock_gettime(CLOCK_THREAD_CPUTIME_ID,&t);
  return 1000000000LL*t.tv_sec+t.tv_nsec;
}
inline void _delay_ms(int ms){
  auto end=cpuNs()+1000000LL*ms;
  while(cpuNs()<end){}
}

#pragma once
#include <FreeRTOS.h>
#include <task.h>
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>
#define HIGH 1
#define LOW 0
#define OUTPUT 1
#define INPUT_PULLUP 2
#define FALLING 3
#define F(x) x
#define digitalPinToInterrupt(x) (x)
inline void pinMode(int,int){}
extern int pins[20];
inline int digitalRead(int p){ return pins[p]; }
inline void digitalWrite(int p,int x){
  pins[p]=x;
}
extern void (*edge)();
inline void attachInterrupt(int,void (*fn)(),int){edge=fn;}
struct Console {
  void begin(int){}
  int availableForWrite(){ return 63; }
  void print(uint8_t n){ printf("%u",(unsigned)n); }
  void print(unsigned long n){ printf("%lu",n); }
  void print(char c){ putchar(c); }
  void print(const char* s){ fputs(s,stdout); }
  void println(){ putchar('\n'); }
  void println(const char* s){ puts(s); }
  void println(unsigned long v){ printf("%lu\n",v); }
};
extern Console Serial;

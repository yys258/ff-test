#ifndef _TIMER_DEF_H_
#define _TIMER_DEF_H_
//该文件用于存放所有的定时器函数及变量
#define MAX_PHONE_ASK_TIMER 50000//50ms

volatile unsigned char ucShouldHrt;
volatile unsigned char ucShouldData;
volatile unsigned char ucShouldTest;

void heartbeat_timeout(void *pargu);
void data_timeout(void *pargu);
void test_timeout(void *pargu);

#endif

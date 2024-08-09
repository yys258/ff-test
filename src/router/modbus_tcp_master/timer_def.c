#include <stdio.h>
#include <time.h>
#include <sys/time.h>

#include "timer_def.h"
#include "timeout.h"
//该文件用于存放所有的定时器函数及变量
volatile unsigned char ucShouldHrt=0;
volatile unsigned char ucShouldData=0;
volatile unsigned char ucShouldTest=0;

void heartbeat_timeout(void *pargu)
{
	ucShouldHrt=1;
}

void data_timeout(void *pargu)
{
	ucShouldData = 1;
}

void test_timeout(void *pargu)
{
	ucShouldTest = 1;
}


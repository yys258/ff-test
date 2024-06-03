#ifndef TIMEOUT_HDR
#define TIMEOUT_HDE


/*
*  timer functions
*/
struct callout
{
	struct callout *next;
	void (*pfun)(void *pargu);
	void *pargu;
	struct timeval time;
};
void timeout(void (*pfun)(void *pargu),void *pargu,struct timeval delay_time);
int untimeout(void (*pfun)(void *pargu),void *pargu);
void calltimeout(void);
struct timeval* timeleft(struct timeval *ptmlft);

extern void fatal_error(const char *format,...);
extern void APP_TRACE(const char *format,...);
extern struct callout *pcallout ;
#endif

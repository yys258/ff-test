#include <sys/time.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <stdarg.h>
#include <time.h>
#include "timeout.h"

 void timeout(void (*pfun)(void *pargu),void *pargu,struct timeval delay_time)
{
	struct timeval timenow;
	struct callout *newp,*p,**pp;
 //       APP_TRACE("timeout");
	if(NULL==(newp=(struct callout *)malloc(sizeof(struct callout))))
	{
		APP_TRACE("timeout mem alloc err");
		fatal_error("timeout mem alloc err");
	}
	newp->pfun=pfun;
	newp->pargu=pargu;
	gettimeofday(&timenow,NULL);
	newp->time.tv_sec=timenow.tv_sec+delay_time.tv_sec;
	newp->time.tv_usec=timenow.tv_usec+delay_time.tv_usec;
	for(pp=&pcallout;(p=*pp);pp=&p->next)
	{
		if((newp->time.tv_sec<p->time.tv_sec)
			||
			(newp->time.tv_sec==p->time.tv_sec
			 &&
			 newp->time.tv_usec<p->time.tv_usec)
			 )
			 break;
	}
	newp->next=p;
	*pp=newp;
        
//        APP_TRACE("lev timeout");
}

int untimeout(void (*pfun)(void *pargu),void *pargu)
{
	struct callout *p,**pp;
  //      APP_TRACE("untimeout");
	for(pp=&pcallout;(p=*pp);pp=&p->next)
	{
		if((p->pfun==pfun) && (p->pargu==pargu))
		{
			*pp=p->next;
			free((char *)p);
			break;
		}
	}
     return 0;
    //    APP_TRACE("lev untimeout");
}

void calltimeout(void)
{
	struct timeval timenow;
	struct callout *p,**pp;
	gettimeofday(&timenow,NULL);
//        APP_TRACE("calltimeout");
	for(pp=&pcallout;(p=*pp);pp=&p->next)
	{
		if((p->time.tv_sec<timenow.tv_sec)
			||
			((p->time.tv_sec==timenow.tv_sec)
			  &&
			  (p->time.tv_usec<=timenow.tv_usec)
			))
		{
//                        APP_TRACE("call fun");
			(*p->pfun)(p->pargu);
			*pp=p->next;
			free((char *)p);
//			continue;
                        break;
		}
		else
			break;
	}
//        APP_TRACE("lev calltimeout");
}

struct timeval* timeleft(struct timeval *ptmlft)
{
	struct callout *p;
	struct timeval timenow;

	if(NULL==pcallout)
	{
                
                //APP_TRACE("pcallout NULL");
		return NULL;
	}
	p=pcallout;

	gettimeofday(&timenow,NULL);
//     APP_TRACE("pcallout sec %u usec %u timenow sec %u usec %u",p->time.tv_sec, p->time.tv_usec,timenow.tv_sec,timenow.tv_usec);
	ptmlft->tv_sec=p->time.tv_sec-timenow.tv_sec;
	ptmlft->tv_usec=p->time.tv_usec-timenow.tv_usec;
	if(ptmlft->tv_usec<0)
	{
		ptmlft->tv_usec+=1000000;
		ptmlft->tv_sec-=1;
	}
	if(ptmlft->tv_sec<0)
		ptmlft->tv_sec=ptmlft->tv_usec=0;
	// buffalo changed 20070727
	
	if(ptmlft->tv_usec%10000)
	{
	  ptmlft->tv_usec+=10000;
//	ptmlft->tv_sec+=2;
	}  
	
	//buffalo end
  //      APP_TRACE("tmlft sec %u usec %u",ptmlft->tv_sec,ptmlft->tv_usec);
	return ptmlft;
}

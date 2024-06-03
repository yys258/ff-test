#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <time.h>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <arpa/inet.h>
#include <getopt.h>
#include <stdarg.h>
#include <syslog.h>
#include <cyutils.h>
#include <cy_conf.h>
//#include "httpd.h"
#include <bcmnvram.h>
#include <code_pattern.h>
//#include <utils.h>
//#include <shutils.h>
#include <signal.h>
#include <sys/wait.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <error.h>
#include <sys/signal.h>
#include "revision.h"

int main(int argc, char **argv)
{
	char softver[128] = {0};
	sprintf(softver, "OneBox-A51_V2.10.1 ( %s ) %s%s", BUILD_DATE, nvram_safe_get("dist_type"), DIST_OPT);
	//sprintf(softver, "%s%s %s%s", CYBERTAN_VERSION, MINOR_VERSION, nvram_safe_get("dist_type"), DIST_OPT);
	nvram_set("softver", softver);
	{
		FILE *fversiontime = NULL;

		fversiontime = fopen("/tmp/version", "w");
		if(fversiontime!=NULL){
			fprintf(fversiontime, "%s\n", softver);
			fclose(fversiontime);
		}
	}
	
	char scTime[32]= {0};
	time_t time_now;
	struct tm *ptrStruTm;
	time(&time_now);
	ptrStruTm=gmtime(&time_now);
	//sprintf(scTime, "%4d%02d%02d%02d%02d", (1900+ptrStruTm->tm_year), (1+ptrStruTm->tm_mon),ptrStruTm->tm_mday,ptrStruTm->tm_hour, ptrStruTm->tm_min);

	char szTmpDate[40]={0};
	char szMonth[4]={0};
	int iYear,iMonth,iDay;
	const int  MONTH_PER_YEAR=12;
	const char szEnglishMonth[12][4]={ "Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec"};
	sprintf(szTmpDate,"%s",__DATE__);
	sscanf(szTmpDate,"%s %d %d",szMonth,&iDay,&iYear);
  {
	int i=0;
	for(i=0;i<MONTH_PER_YEAR;i++)
	{
		if(strncmp(szMonth,szEnglishMonth[i],3)==0)
		{
	           iMonth=i+1;
		       break;
		}
	}
  }
	sprintf(scTime, "%4d%02d%02d", iYear,iMonth, iDay);

	FILE *fversiontime = NULL;
	fversiontime = fopen("/tmp/fw_version", "w");
	if(fversiontime!=NULL){
		fprintf(fversiontime, "%s", scTime);
		fclose(fversiontime);
	}
	
	FILE *fp = fopen("/tmp/loginprompt", "wb");
	if(fp != NULL){
		fprintf(fp, "Router v2.0 %s (c) 2012 \nRelease: " BUILD_DATE " (SVN revision: %s)\n", DIST, SVN_REVISION);
		fclose(fp);
	}

	main_httpd(argc, argv);

	return 0;
}

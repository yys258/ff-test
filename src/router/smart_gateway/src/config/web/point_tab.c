#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <bcmnvram.h>

#include "point_tab.h"
#include "../log/log.h"

static void point_tab_lock(char *name)
{
	char lock[64]="";
	sprintf(lock,"%s_lock", name);
	nvram_set(lock, "1");
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"point_tab_lock");
}

static void point_tab_unlock(char *name)
{
	char lock[64]="";
	sprintf(lock,"%s_lock", name);
	nvram_unset(lock);
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"point_tab_unlock");
}

static void point_tab_wait(char *name)
{
	char lock[64]="";
	sprintf(lock,"%s_lock", name);
	int cnt = 5*1000;
	while(nvram_match(lock,"1")&&(cnt--)) {
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"point_tab_wait");
		usleep(1000);
	}
}

static void  point_table_set(char *name, char *value)
{
	char filename[64]="";
	sprintf(filename, "%s/%s",EMMC_DIR, name);

	point_tab_lock(name);
	FILE *fp = fopen(filename, "w");
	if(fp) {
		fprintf(fp, value);
		fclose(fp);
	}
	sync();
	point_tab_unlock(name);
	
}
static int point_table_get(char *name, char *value, int maxlen)
{
	int ret = 0;
	char filename[64]="";
	sprintf(filename, "%s/%s",EMMC_DIR, name);
	point_tab_wait(name);
	int fd = open(filename, O_RDONLY);
	if(fd>0) {
		ret = read(fd, value, maxlen);
		close(fd);	
	}
	
	return ret;
}

void data_set(char *name, char *value)
{
	if(nvram_match(USE_EMMC,"1")) {
		point_table_set(name, value);
	}
	else {
		nvram_set(name, value);
	}
}

void data_get(char *name, char *value, int maxlen)
{
	if(nvram_match(USE_EMMC,"1")) {
		point_table_get(name, value, maxlen);
	}
	else {
		strcpy(value, nvram_safe_get(name));
	}
}

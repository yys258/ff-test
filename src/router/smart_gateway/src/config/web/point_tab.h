#ifndef _POINT_TAB_H_
#define _POINT_TAB_H_

#define EMMC_DIR "/tmp/sda1"
#define USE_EMMC "use_emmc"

void data_set(char *name, char *value);
void data_get(char *name, char *value, int maxlen);
#endif

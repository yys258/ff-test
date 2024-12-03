/**
 * Copyright (c), 2012~2018 iot.10086.cn All Rights Reserved
 * @file        utils.c
 * @brief
 */

/*****************************************************************************/
/* Includes                                                                  */
/*****************************************************************************/
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <sys/wait.h>
#include <pthread.h>
#include "wolfssl/wolfcrypt/md5.h"
#include "utils.h"
#include "log.h"
/*****************************************************************************/
/* Local Definitions ( Constant and Macro )                                  */
/*****************************************************************************/

/*****************************************************************************/
/* Structures, Enum and Typedefs                                             */
/*****************************************************************************/

/*****************************************************************************/
/* Local Function Prototype                                                  */
/*****************************************************************************/

/*****************************************************************************/
/* Local Variables                                                           */
/*****************************************************************************/

/*****************************************************************************/
/* Global Variables                                                          */
/*****************************************************************************/

/*****************************************************************************/
/* Function Implementation                                                   */
/*****************************************************************************/
uint16_t set_16bit_le(uint8_t* buf, uint16_t val)
{
    buf[0] = val & 0xFF;
    buf[1] = (val >> 8) & 0xFF;
    return 2;
}

uint16_t get_16bit_le(uint8_t* buf, uint16_t* val)
{
    *val = (buf[1] << 8) | buf[0];
    return 2;
}

uint16_t set_16bit_be(uint8_t* buf, uint16_t val)
{
    buf[0] = (val >> 8) & 0xFF;
    buf[1] = val & 0xFF;
    return 2;
}

uint16_t get_16bit_be(uint8_t* buf, uint16_t* val)
{
    *val = (buf[0] << 8) | buf[1];
    return 2;
}

uint16_t set_32bit_le(uint8_t* buf, uint32_t val)
{
    buf[0] = val & 0xFF;
    buf[1] = (val >> 8) & 0xFF;
    buf[2] = (val >> 16) & 0xFF;
    buf[3] = (val >> 24) & 0xFF;
    return 4;
}

uint16_t get_32bit_le(uint8_t* buf, uint32_t* val)
{
    *val = (buf[3] << 24) | (buf[2] << 16) | (buf[1] << 8) | buf[0];
    return 4;
}

uint16_t set_32bit_be(uint8_t* buf, uint32_t val)
{
    buf[0] = (val >> 24) & 0xFF;
    buf[1] = (val >> 16) & 0xFF;
    buf[2] = (val >> 8) & 0xFF;
    buf[3] = val & 0xFF;
    return 4;
}

uint16_t get_32bit_be(uint8_t* buf, uint32_t* val)
{
    *val = (buf[0] << 24) | (buf[1] << 16) | (buf[2] << 8) | buf[3];
    return 4;
}

int32_t hex_to_str(uint8_t* strHex, uint8_t* str, uint16_t len)
{
    uint16_t i, j, k;
    uint8_t  data_buf[2] = { 0 };

    for (i = 0, j = 0; i < len; i++) {
        for (k = 0; k < 2; k++) {
            if ((strHex[j] >= '0') && (strHex[j] <= '9'))
                data_buf[k] = strHex[j] - '0';
            else if ((strHex[j] >= 'a') && (strHex[j] <= 'f'))
                data_buf[k] = strHex[j] - 'a' + 10;
            else if ((strHex[j] >= 'A') && (strHex[j] <= 'F'))
                data_buf[k] = strHex[j] - 'A' + 10;
            else
                return -1;
            j++;
        }
        str[i] = ((data_buf[0] << 4) | data_buf[1]);
    }

    return 0;
}

void str_to_hex(uint8_t* strHex, uint8_t* str, uint16_t Len)
{
    char ddl, ddh;
    int  i;

    for (i = 0; i < Len; i++) {
        ddh = 48 + str[i] / 16;
        ddl = 48 + str[i] % 16;
        if (ddh > 57) ddh = ddh + 7;
        if (ddl > 57) ddl = ddl + 7;
        strHex[i * 2]     = ddh;
        strHex[i * 2 + 1] = ddl;
    }
    strHex[Len * 2] = '\0';
}

#ifndef RAND_MAX
#define RAND_MAX 2147483647
#endif

int32_t rand_number(int32_t min, int32_t max)
{

    static int32_t s_seed = 0;
    assert(max > min);

    if (s_seed == 0) {
        s_seed = time(NULL);
        srand(s_seed);
    }

    int32_t _rand = rand();
    _rand         = min + (int32_t)((double)((double)(max) - (min) + 1.0) * ((_rand) / ((RAND_MAX) + 1.0)));
    return _rand;
}

/*  */
static void *system_pthread_impl(void *arg)
{
    int8_t *cmd = (int8_t *)arg;

    logd("system pthread for:%s", cmd);

    system(cmd);

    return NULL;
}

int32_t system_pthread(const int8_t *cmd)
{
    pthread_t pid;

    return pthread_create(&pid, NULL, system_pthread_impl, (void *)cmd);
}

int32_t system_call(const int8_t *cmd, int8_t *result, size_t len)
{
    int32_t status, ret = 0;
    char *line  = NULL;
    size_t size = 0;

    memset(result, 0, len);
    fflush(stdout);
    fflush(stderr);

    FILE *fp = popen((char *)cmd, "r");
    if (fp) {
        while (getline(&line, &size, fp) > 0) {
            char *find = strchr(line, '\n');
            if (find)
                *find = '\0';

            strcat(result, line); //获取全部输出
            // strcpy((char *)result, line);
        }
        free(line);

        // while (fgets((char *)result, len, fp)) {
        //     char *find = strchr(result, '\n');
        //     if (find)
        //         *find = '\0';
        // }

        status = pclose(fp);
        if (WIFEXITED(status)) {
            ret = WEXITSTATUS(status);
            // logd("system call(%s) exit status:%d, result:%s", cmd, ret, result);
        } else if (WIFSIGNALED(status)) {
            ret = -1;
            loge("system call(%s) signaled:%d", cmd, WTERMSIG(status));
        } else if (WIFSTOPPED(status)) {
            ret = -1;
            loge("system call(%s) stoped:%d", cmd, WSTOPSIG(status));
        }

        if (strlen(result) == 0) {
            // logw("system call(%s) return empty", cmd);
            ret = -1;
        }
    }

    return ret;
}

int32_t md5_calc(const int8_t *input, uint16_t input_len, int8_t *output)
{
    wc_Md5 context;
    uint8_t hex_output[MD5_DIGEST_SIZE] = {0};

    if (wc_InitMd5(&context) != 0) {
        loge("Error initializing MD5 context!");
        return -1;
    }
    
    if (wc_Md5Update(&context, (const uint8_t *)input, input_len) != 0) {
        loge("Error updating MD5 context!");
        return -1;
    }

    if (wc_Md5Final(&context, hex_output) != 0) {
        loge("Error finalizing MD5 context!");
        return -1;
    }

    // hex_to_str(hex_output, output, MD5_DIGEST_SIZE);
    for(int i=0; i<MD5_DIGEST_SIZE; i++)
    {
        sprintf((char *)&output[i*2], "%02x", hex_output[i]);
    }
    // logd("input:%s, output:%s", input, output);

    return 0;
}

int8_t *build_uuid(int8_t *buf)
{
    const char *c = "89ab";
    char *p = (char *)buf;
    int32_t n;

    for (n = 0; n < 16; ++n)
    {
        int b = rand()%255;

        switch(n)
        {
            case 6:
                sprintf(p, "4%x", b%15);
                break;
            case 8:
                sprintf(p, "%c%x", c[rand()%strlen(c)], b%15);
                break;
            default:
                sprintf(p, "%02x", b);
                break;
        }

        p += 2;

        switch(n)
        {
            case 3:
            case 5:
            case 7:
            case 9:
                *p++ = '-';
                break;
        }
    }

    *p = 0;

    return buf;
}

/**
 * Copyright (c), 2012~2020 iot.10086.cn All Rights Reserved
 *
 * @file data_types.h
 * @brief 数据类型定义。
 */

#ifndef __DATA_TYPES_H__
#define __DATA_TYPES_H__

/*****************************************************************************/
/* Includes                                                                  */
/*****************************************************************************/
#include <stddef.h>

#include "defines.h"

#ifdef __cplusplus
extern "C" {
#endif

/*****************************************************************************/
/* External Definition ( Constant and Macro )                                */
/*****************************************************************************/
#if CONFIG_HAVE_STDINT
#include <stdbool.h>
#include <stdint.h>

typedef bool  boolean;
#define TRUE  true
#define FALSE false

#else
typedef signed char        int8_t;
typedef unsigned char      uint8_t;
typedef signed short       int16_t;
typedef unsigned short     uint16_t;
typedef signed int         int32_t;
typedef unsigned int       uint32_t;
// typedef signed long long   int64_t;
// typedef unsigned long long uint64_t;
typedef signed long int    int64_t;
typedef unsigned long int  uint64_t;

#ifndef boolean
typedef unsigned char boolean;
#define TRUE  1
#define FALSE 0
#endif

#endif

typedef float  float32_t;
typedef double float64_t;

#if CONFIG_PLAT_ARCH_64BIT
typedef long long handle_t;
typedef long long ptr_t;
#else
typedef int handle_t;
typedef int ptr_t;
#endif

#ifndef NULL
#define NULL 0
#endif

/*****************************************************************************/
/* External Structures, Enum and Typedefs                                    */
/*****************************************************************************/
// struct buffer_t
// {
//     uint8_t *buf;
//     uint32_t buf_len;
// };

// struct flexible_array
// {
//     uint16_t len;
//     int8_t array[];
// };


/*****************************************************************************/
/* External Variables and Functions                                          */
/*****************************************************************************/

#ifdef __cplusplus
}
#endif

#endif

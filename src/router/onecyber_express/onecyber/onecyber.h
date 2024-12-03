
#ifndef __ONECYBER_H__
#define __ONECYBER_H__

/*****************************************************************************/
/* Includes                                                                  */
/*****************************************************************************/
#include "tm_api.h"

#ifdef __cplusplus
extern "C"
{
#endif

/*****************************************************************************/
/* External Definition（Constant and Macro )                                 */
/*****************************************************************************/

/*****************************************************************************/
/* External Structures, Enum and Typedefs                                    */
/*****************************************************************************/
typedef enum {
    PLAT_ConnNone = 0,        //未连接到平台
    PLAT_GetConf,             //获取配置信息
    PLAT_GetConnInfo,         //获取平台连接信息(MQTT连接三元组)
    PLAT_ConnInit,            //准备连接平台
    PLAT_ConnLogin,           //
    PLAT_ConnOK,              //平台连接成功，此时可进行收发数据处理
    PLAT_ConnExit,            //平台异常，需要退出，并重新连接
} PLAT_STAT;


/*****************************************************************************/
/* External Variables and Functions                                          */
/*****************************************************************************/
void platform_conn_handle(struct tm_plat_config_t *plat_cfg, 
                          struct tm_cb_tbl_t *cb_tbl,
                          PLAT_STAT *plat_conn_stat);


#ifdef __cplusplus
}
#endif

#endif
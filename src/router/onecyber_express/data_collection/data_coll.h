
#ifndef __DATA_COLL_H__
#define __DATA_COLL_H__

/*****************************************************************************/
/* Includes                                                                  */
/*****************************************************************************/
#include "tm_api.h"
#include "tm_user.h"
#include "onecyber.h"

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
    DATA_COLL_Init = 0,     //数据采集任务还没启动
    DATA_Coll_OK,           //数据采集成功
    DATA_Coll_NoData,       //未采集到数据
    DATA_Coll_NoUpload,     //未上报数据
} DATA_COLL_TASK_STAT;

typedef enum {
    COLL_STARTUP = 1<<0,     //上电时采集一次
    COLL_PERIOD  = 1<<1,     //周期性采集
    COLL_TRIGER  = 1<<2,     //触发采集
    COLL_ONCE    = 1<<3,     //立即采集一次
} DATA_COLL_TASK_TYPE;

/* 数据采集回调函数原型 */
typedef DATA_COLL_TASK_STAT (*cb_func)(DATA_COLL_TASK_TYPE, void *);

/* 数据采集任务链表 */
typedef struct data_coll_task {
    int8_t *name;
    int32_t period;
    uint8_t type;
    uint64_t time;
    cb_func func;
    DATA_COLL_TASK_STAT stat;
    void *data;
} data_coll_task_t;


/*****************************************************************************/
/* External Variables and Functions                                          */
/*****************************************************************************/
int32_t data_coll_init(struct tm_plat_config_t *plat_cfg, struct tm_cb_tbl_t *cb_tbl);
void data_coll_deinit(void);
void data_coll_handle(PLAT_STAT *plat_conn_stat);

int32_t data_coll_wifiInfo(prop_wifiInfo_t *wifiInfo);
int32_t data_coll_blackWhite(prop_blackWhite_t *blackWhite);
int32_t data_coll_warning(int8_t *desc);
int32_t data_coll_reboot(int8_t *val);
int32_t data_coll_reset(int8_t *val);
int32_t data_coll_enable_lan(int8_t *enable);
int32_t data_coll_ota(ota_upgrade_t *upgrade_param);
int32_t data_coll_ping(svc_ping_in_t *in_param, svc_ping_out_t *out_param, int8_t isCleanUp);
int32_t data_coll_tracert(svc_tracert_in_t *in_param, svc_tracert_out_t *out_param, int8_t isCleanUp);

#ifdef __cplusplus
}
#endif

#endif
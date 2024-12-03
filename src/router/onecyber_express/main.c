/**
 * Copyright (c), 2012~2020 iot.10086.cn All Rights Reserved
 *
 * @file main.c
 * @brief
 */

/*****************************************************************************/
/* Includes                                                                  */
/*****************************************************************************/
#include "log.h"
#include "plat_osl.h"
#include "err_def.h"
#include "data_types.h"
#include "data_coll.h"
#include "onecyber.h"
#include "defines.h"


/*****************************************************************************/
/* Global Variables                                                          */
/*****************************************************************************/
 PLAT_STAT plat_conn_stat = PLAT_ConnNone;

/*****************************************************************************/
/* Function Implementation                                                   */
/*****************************************************************************/
int main(int arg, char* argv[])
{
    struct tm_plat_config_t *plat_cfg = NULL;
    struct tm_cb_tbl_t *cb_tbl        = NULL;


    // logd("******** onecyber_express %s(compile time:%s %s) ********", SDK_VERSION, __DATE__, __TIME__);

    plat_cfg = osl_malloc_with_zero(sizeof(struct tm_plat_config_t));
    if (plat_cfg == NULL)
    {
        return ERR_NO_MEM;
    }

    cb_tbl = osl_malloc_with_zero(sizeof(struct tm_cb_tbl_t));
    if (cb_tbl == NULL)
    {
        return ERR_NO_MEM;
    }


    while (TRUE)
    {
        platform_conn_handle(plat_cfg, cb_tbl, &plat_conn_stat);

        data_coll_handle(&plat_conn_stat);

        // time_delay_ms(200);
    }


    osl_free(plat_cfg);

    osl_free(cb_tbl);

    return 0;
}

#ifndef __DATA_COLL_API_H__
#define __DATA_COLL_API_H__

/*****************************************************************************/
/* Includes                                                                  */
/*****************************************************************************/
#include "tm_api.h"
#include "tm_user.h"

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


/*****************************************************************************/
/* External Variables and Functions                                          */
/*****************************************************************************/
int32_t data_coll_dev_conf_impl(struct tm_plat_config_t *plat_cfg);
int32_t data_update_dev_conf_impl(struct tm_plat_config_t *plat_cfg, int8_t isRegistered);

int32_t data_coll_info01_impl(prop_OneBox_Info01_t *info01, int8_t isCleanUp);
int32_t data_coll_info02_impl(prop_OneBox_Info02_t *info02, int8_t isCleanUp);
int32_t data_coll_status_impl(prop_OneBox_Status_t *status, int8_t isCleanUp);
int32_t data_coll_netinfo01_impl(prop_OneBox_NetInfo01_t *netInfo01, int8_t isCleanUp);
int32_t data_coll_netinfo02_impl(prop_OneBox_NetInfo02_t *netInfo02, int8_t isCleanUp);
int32_t data_coll_LBS_impl(prop_OneNET_LBS_t LBSInfo[], uint8_t *cnt, int8_t isCleanUp);
int32_t data_coll_RSRP_impl(prop_downlinkRSRP_t *RSRP, int8_t isCleanUp);
int32_t data_coll_RSSI_impl(prop_downlinkRSSI_t *RSSI, int8_t isCleanUp);
int32_t data_coll_flow_impl(prop_flow5G_t *flow, int8_t collType, int8_t isCleanUp);
int32_t data_coll_gwIP_impl(int8_t *IP, size_t length, int8_t isCleanUp);
int32_t data_coll_accessDev_impl(prop_accessDevice_t accessDev[], uint8_t *cnt, int8_t isCleanUp);

int32_t data_coll_wifiInfo_get_impl(prop_wifiInfo_t *wifiInfo, int8_t isCleanUp);
int32_t data_coll_wifiInfo_set_impl(prop_wifiInfo_t *wifiInfo);
int32_t data_coll_blackWhite_get_impl(prop_blackWhite_t *blackWhite, int8_t isCleanUp);
int32_t data_coll_blackWhite_set_impl(prop_blackWhite_t *blackWhite);
int32_t data_coll_enable_lan_get_impl(int8_t *enable, size_t length, int8_t isCleanUp);
int32_t data_coll_enable_lan_set_impl(int8_t *enable);
int32_t data_coll_ota_get_impl(ota_inform_t *ota_info, int8_t isCleanUp);
int32_t data_coll_ota_set_impl(ota_upgrade_t *upgrade_param, ota_progress_t *progress_param);

int32_t data_coll_ping_impl(svc_ping_in_t *in_param, svc_ping_out_t *out_param, int8_t isCleanUp);
int32_t data_coll_tracert_impl(svc_tracert_in_t *in_param, svc_tracert_out_t *out_param, int8_t isCleanUp);

#ifdef __cplusplus
}
#endif

#endif
#ifndef __DEFINES_H__
#define __DEFINES_H__

/*****************************************************************************/
/* Includes                                                                  */
/*****************************************************************************/

#ifdef __cplusplus
extern "C"
{
#endif

/*****************************************************************************/
/* External Definition ( Constant and Macro )                                 */
/*****************************************************************************/
#define CONFIG_SEND_BUF_LEN_MAX             20480
#define CONFIG_RECV_BUF_LEN_MAX             20480
#define CONFIG_PACKET_PAYLOAD_LEN_MAX       20000
#define CONFIG_MQTT_HEARTBEAT_TIME          60
#define CONFIG_REPLY_TIMEOUT_MAX            5000


#ifdef __cplusplus
}
#endif

#endif //__CONFIG_H__
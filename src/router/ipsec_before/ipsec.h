/**add by xucaiyi at 2012-4*/
#ifndef _ipsec_h
#define _ipsec_h
struct ipsec_conn
{
    struct ipsec_conn *prev;
    char *conn; struct ipsec_conn *next;
};
struct ipsec_cert
{
    struct ipsec_conn * prev;
    char *certName;
    struct ipsec_cert * next;
};
#define IPSEC_SERVER_NUM 3
#define IPSEC_CLIENT_NUM 3
#define IPSEC_CERT_NUM 6
#define IPSEC_CONN_MAX_SIZE 4096
#define IPSEC_CERT_MAX_SIZE 1000
#define ENABLE_ADVANCED_SETTING "Enabled"
#define DISABLED_ADVANCED_SETTING "Disabled"

#define IPSEC_MODE_TUNNEL "tunnel"
#define IPSEC_MODE_TRANSPORT "transport"

#define IPSEC_ROLE_CLIENT "client"
#define IPSEC_ROLE_SERVER "server"
#define IPSEC_CONN_ENABLED "on"
#define IPSEC_CONN_DISABLED "off"

#define IPSEC_CONN_ROLE_SIZE 20
#define IPSEC_CONN_MODE_SIZE 20
#define IPSEC_CONN_ADVANCED_ENABLE_SIZE 10
#define IPSEC_CONN_ENABLE_SIZE 4
#define IPSEC_CONN_NAME_SIZE 20
#define IPSEC_CONN_ID_SIZE 100
#define IPSEC_CONN_IP_SIZE 30
#define IPSEC_CONN_MAX_NUM 50
#define IPSEC_CERT_MAX_NUM 10
#define IPSEC_CERT_NAME_SIZE 20
#define AUTH_METHOD_PSK "psk"
#define AUTH_METHOD_X509 "X509Cert"
//nvram definition
#define CERT_COUNT_NVRAM "certCount"
#define X509_AUTH_VALUE "X509CertAuth"
#define PSK_AUTH_VALUE "PskAuth"
#define AUTH_NVRAM "AuthMethod"
#define REMOTECERT "remoteCert"
#define LOCALCERT "localCert"

#define NAT_TRAVERAL_NVRAM "ipsecNatTrav"
#define ENABLE_NAT_TRAVER_VALUE "on"
#define DISABLE_NAT_TRAVER_VALUE "off"
#define IPSEC_PLUTO_DEBUG_LEVEL "ipsecDebugLevel"
extern struct ipsec_conn *ipsec_get_conn(struct ipsec_conn *ipsec_conn_head, int index);
extern int ipsec_get_conns(struct ipsec_conn *ipsec_conn_head);
extern void ipsec_set_conf(struct ipsec_conn *ipsec_conn_head);
extern void ipsec_set_nvram(struct ipsec_conn *ipsec_conn_head);
extern void ipsec_set_enable(struct ipsec_conn *ipsec_conn_head, int index);
extern void ipsec_set_disable(struct ipsec_conn *ipsec_conn_head, int index);
extern void ipsec_append_conf_normal(char *ipsec_mode, char *ipsec_role,char *ipsec_enableAdvanced, char *ipsec_connName, char *ipsec_enable,
         char *ipsec_localhostAddr, char *ipsec_localSubnet, char *ipsec_localId,
         char *ipsec_remoteAddr, char *ipsec_remoteSubnet, char *ipsec_remoteId);
extern void ipsec_append_conf_detection(char *ipsec_enableDPD, char *ipsec_dpdInterval,char *ipsec_dpdTimeout,char *ipsec_dpd_action);
extern void ipsec_enable_E(char *conn);
extern void ipsec_disable_E(char *conn);
extern void ipsec_set_certConf(char *auth_value);
extern void ipsec_set_connCerts(char *ipsec_connName, char *auth_value);
void ipsec_append_conf_advanced(char *ipsec_IKE_ENCRYPTION, char *ipsec_IKE_INTEGRITY, char *ipsec_IKE_GROUPTYPE, char *ipsec_ikeLifetime, 
	char *ipsec_ESP_ENCRYPTION,char *ipsec_ESP_INTEGRITY,char *ipsec_ESP_GROUPTYPE, char *ipsec_espKeylife);
extern void secret_parse(char *ipsec_role, char *ipsec_remoteId, char *ipsec_localId, char * ipsec_remoteAddr, char *ipsec_localAddr,char *AUTH, char *auth_value) ;
extern void ipsec_cert_set_nvram(struct ipsec_cert *ipsec_cert_first);
extern void ipsec_init_certCount(struct ipsec_cert *ipsec_cert_first);
int ipsec_cert_inc_count(char *ipsec_certName);
char *ipsec_unset_connCerts(char *ipsec_connName);
extern void ipsec_read_secrets(void);
#ifdef HAVE_IKEv2
extern void ipsec_append_conf_advanced_ikev2(char *ipsec_enableIKEv2,char *ipsec_ikev2_action);
extern void ipsec_append_conf_advanced_xauth(char *ipsec_role,char *ipsec_xauth,char *ipsec_xauthuser, char *ipsec_xauthpasswd, char *ipsec_modecfg);
extern int ipsec_xauth_conns(struct ipsec_conn *ipsec_conn_head);
#endif
#ifdef HAVE_L2TP_OVER_IPSEC
extern void l2tp_over_ipsec_config();
#endif
#define XCY_IPEC_CONN_ENTRIES 15
#define IPSEC_BUFF_SIZE 1024
#endif
/*end add by xucaiyi */

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include "common.h"
#include "log.h"
#include "curl/curl.h"
#define TMP_FILE "/tmp/curl_test.html"
#define HTML_BUFFER_SIZE 1024*800
#define HTTP_POST "Content-Type:application/json;charset=UTF-8\r\nConnection: close\r\nContent-Length: %d\r\n\r\n"
#ifdef HAVE_FF2220220408RFBP
uint8_t mqtt_paload[5 *1024] = "";
#endif
static int file_exists(char *filename) 
{
    return (access(filename, 0) == 0);
}
static size_t write_callback(void *ptr, size_t size, size_t nmemb, void *stream) 
{
    int len = size * nmemb;
    int written = len;
    FILE *fp = NULL;
    fp = fopen((char *)stream, "wb");
    if (fp) 
    {
        fwrite((char*)ptr, size, nmemb, fp);
#ifdef HAVE_FF2220220408RFBP
		memset(mqtt_paload, 0, sizeof(mqtt_paload));
		strcpy(mqtt_paload, (char *)ptr);
#endif
    }
    fclose(fp);
    return written;
}
#ifdef HAVE_FF3720200314Q0LX
char *curl_post_with_header(ct_t *ct, char *SystemTime, char* url, char* data) 
{
    char src_html[HTML_BUFFER_SIZE]={0};
#define SHA1_DIGEST_SIZE      (20)
    CURL *curl;
    CURLcode res;
	long response_code;
	char token[256] = "", Signature[256] = "", Tenant_Id[256] = "", AppKey[256] = "", Appsecret[256] = "", outken[128] = "";
	struct curl_slist *headers=NULL;
	int outlen = 16;
	char lpbuf[2048] = "";  
	unsigned char timeout[64] = "";
	sprintf(timeout, "curlopt_timeout%d", (ct->idx + 1));
	unsigned char timeout_str[32] = "";
	sprintf(timeout_str, "%s", nvram_default_get(timeout, "5000"));
	int curl_timeout = atoi(timeout_str);
	sprintf(lpbuf,"Content-Length: %d",strlen(data)); 
    utils_hmac_sha1(SystemTime, strlen(SystemTime), token, nvram_safe_get("app_secret"), strlen(nvram_safe_get("app_secret")));
    SMTGW_APP_DUMP_BUFFER(SHA1_DIGEST_SIZE, token);
    base64_encode(token, SHA1_DIGEST_SIZE, outken);
    outken[strlen(outken)-1]='\0';
    DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"outken = %s\n", outken);
    sprintf(Signature, "Signature: %s", outken);
    sprintf(Tenant_Id, "Tenant-Id: %s", nvram_safe_get("tenant_id"));
    sprintf(AppKey, "AppKey: %s", nvram_safe_get("app_key"));
    sprintf(Appsecret, "Appsecret: %s", nvram_safe_get("app_secret"));
    headers = curl_slist_append(headers, "Content-Type: application/json;charset=UTF-8");
    curl_slist_append(headers, lpbuf);
    curl_slist_append(headers, Signature);
    curl_slist_append(headers, Tenant_Id);
    curl_slist_append(headers, AppKey);
    curl_slist_append(headers, Appsecret);
    DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"lpbuf = %s\n", lpbuf);
   // while(1);
    curl = curl_easy_init();
    if (curl) 
    {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_POST, 1L);
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, data);
		curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);  
		curl_easy_setopt(curl, CURLOPT_WRITEDATA, TMP_FILE);
		curl_easy_setopt(curl, CURLOPT_HEADER, 1);   
		curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);   
		//curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1);
   		//curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 5);
    	curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS, curl_timeout);
        res = curl_easy_perform(curl);
		if (CURLE_OK != res) 
		{
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"res = %d.\n",res);
			if(res == 7)
			{
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"CURLE_COULDNT_CONNECT,and return\n");
				return src_html;
			}
		}
		else
		{
	    	curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"curl_easy_getinfo successful.and retcode: %ld\n",response_code);
#ifdef HAVE_RESTFUL
			if(response_code == 200 || response_code == 202)
#else
			if(response_code == 200)
#endif
			{
				res = 0;
			}
			else
			{
				res = -1;
			}
		}
		FILE *fp = NULL;
        fp = fopen(TMP_FILE, "r");
        
        if (fp) 
	    {
            fread(src_html, HTML_BUFFER_SIZE, 1, fp);   
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "resp data = \n");
			PRINT_APP_TRACE(src_html, 1024);
#ifdef HAVE_RESTFUL
#ifndef HAVE_FF62511000824C6D
			Public_Curl_Publish_Message_Hander(ct, src_html);
#endif
#endif
			fclose(fp);
			unlink(TMP_FILE);
        }
		
        curl_easy_cleanup(curl);
    }
    curl_slist_free_all(headers);
	return src_html;
}
#endif
#ifdef HAVE_FF2220220408RFBP
uint8_t *curl_post(ct_t *ct, uint8_t* url, uint8_t* data, uint8_t *product_secret) 
#elif HAVE_FF1220210311EDSU
int curl_post(ct_t *ct, uint8_t* url, uint8_t* data)
#else
uint8_t *curl_post(ct_t *ct, uint8_t* url, uint8_t* data) 
#endif
{
    CURL *curl;
    CURLcode res;
	long response_code;
	
	char src_html[HTML_BUFFER_SIZE]={0};
	struct curl_slist *headers=NULL;
	
	char lpbuf[1024] = "";  
	unsigned char timeout[64] = "";
	sprintf(timeout, "curlopt_timeout%d", (ct->idx + 1));
	unsigned char timeout_str[32] = "";
	sprintf(timeout_str, "%s", nvram_default_get(timeout, "5000"));
	int curl_timeout = atoi(timeout_str);
#ifdef HAVE_FF3720200314Q0LX_WX
    char *p, *q;
	char HOST[128] = "";
	int len = 0;
	p = strstr(url, "//");
	if(p != NULL)
	{
		q = strstr(p+2, "/");
		if(q != NULL)
		{
			len = strlen(p) - strlen(q) - 2;
			memcpy(HOST, p+2, len);
		}
	}
    char http_token[64]="";
    sprintf(http_token, "http_token%d", ct->idx+1);
    memset(lpbuf, 0, sizeof(lpbuf));
    sprintf(lpbuf, "Content-Length: %d", strlen(data));
    headers = curl_slist_append(headers, "Content-Type: application/json");
    headers = curl_slist_append(headers, lpbuf);
    memset(lpbuf, 0, sizeof(lpbuf));
    sprintf(lpbuf, "Host: %s", HOST);
    headers = curl_slist_append(headers, lpbuf);
    headers = curl_slist_append(headers, "customer_id: 0");
    memset(lpbuf, 0, sizeof(lpbuf));
    sprintf(lpbuf, "tenant_id: %s", nvram_safe_get("tenant_id"));
    headers = curl_slist_append(headers, lpbuf);
    headers = curl_slist_append(headers, "project: indusiot");
    headers = curl_slist_append(headers, "product: base");
#elif HAVE_FF1220210311EDSU
	sprintf(lpbuf,"Content-Length: %d",strlen(data)); 
	headers = curl_slist_append(headers, "Content-Type: application/x-www-form-urlencoded;charset=UTF-8");
#else
	sprintf(lpbuf,"Content-Length: %d",strlen(data)); 
	headers = curl_slist_append(headers, "Content-Type: application/json;charset=UTF-8");
#ifdef HAVE_FF6253300015819B_HTTP
	memset(lpbuf, 0, sizeof(lpbuf));
    sprintf(lpbuf, "appsecret: %s", ct->pa.curl_s.http_appSecret);
    headers = curl_slist_append(headers, lpbuf);
#endif
#endif
    //headers = curl_slist_append(headers, lpbuf);
    curl = curl_easy_init();
    if (curl) 
    {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        //curl_easy_setopt(curl, CURLOPT_HEADER, 1);   
		curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);  
        curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS, curl_timeout);
        curl_easy_setopt(curl, CURLOPT_POST, 1L);
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, data);
		curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);  
		curl_easy_setopt(curl, CURLOPT_WRITEDATA, TMP_FILE);
		//curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1);
   		//curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 5);
        res = curl_easy_perform(curl);
		if (CURLE_OK != res) 
		{
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_DEBUG, "res - %d\n", res);
#ifdef HAVE_FF1220210311EDSU
			return res;
#else
			if(res == 7)
			{
				DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "CURLE_COULDNT_CONNECT, and return\n");
				return src_html;
			}
#endif
		}
		else
		{
	    	curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_DEBUG, "curl send data = \n");
			PRINT_APP_TRACE(data, strlen(data));
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_DEBUG, "curl_easy_getinfo successful.and retcode: %ld\n",response_code);
			common_set_svr_conn_stat(ct->idx + 1, 1);
#ifdef HAVE_RESTFUL
			if(response_code == 200 || response_code == 202)
#else
			if(response_code == 200)
#endif
			{
				res = 0;
#ifdef HAVE_FF2220220408RFBP
				//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "mqtt_paload = \n");
				//PRINT_APP_TRACE(mqtt_paload, sizeof(mqtt_paload));
				Tengxunyun_Parse_Payload(ct, mqtt_paload, product_secret, src_html);
#endif
			}
			else
			{
				res = -1;
#if defined(HAVE_FF70202304116500)
				common_set_svr_conn_stat(ct->idx + 1, 0);
#endif
			}
		}
#ifndef HAVE_FF2220220408RFBP
		FILE *fp = NULL;
        fp = fopen(TMP_FILE, "r");
        
        if (fp) 
	    {
            fread(src_html, HTML_BUFFER_SIZE, 1, fp);   
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_DEBUG, "resp data = %s\n", src_html);
			//PRINT_APP_TRACE(src_html, 1024);
#ifdef HAVE_RESTFUL
#ifndef HAVE_FF62511000824C6D
			Public_Curl_Publish_Message_Hander(ct, src_html);
#endif
#endif
			fclose(fp);
			unlink(TMP_FILE);
        }
#endif		
        curl_easy_cleanup(curl);
    }
    curl_slist_free_all(headers);
#ifdef HAVE_FF1220210311EDSU
	return res;
#else
	return src_html;
#endif
}
#ifdef HAVE_FF3720200314Q0LX_WX
unsigned char* curl_get(char* url, int chn) 
#else
unsigned char* curl_get(char* url) 
#endif
{
    CURL *curl;
    CURLcode res;
	unsigned char src_html[HTML_BUFFER_SIZE]={0};
	//unsigned char key[128];
	nvram_set("get_key_ok", "0");
#ifdef HAVE_FF3720200314Q0LX_WX
    int isadd = 0;
    struct curl_slist *headers=NULL;
    if(strcasestr(url), "authorize?")
    {
        isadd = 1;
        char *p, *q;
    	char HOST[128] = "";
    	int len = 0;
    	p = strstr(url, "//");
    	if(p != NULL)
    	{
    		q = strstr(p+2, "/");
    		if(q != NULL)
    		{
    			len = strlen(p) - strlen(q) - 2;
    			memcpy(HOST, p+2, len);
    		}
    	}
    	char lpbuf[HTML_BUFFER_SIZE*4] = {'\0'};  
        char http_token[64]="";
	    sprintf(http_token, "http_token%d", chn);
    	sprintf(lpbuf,"Host: %s\r\nAuthorization: %s\r\ntenant_id: %s\r\ncustomer_id: 0",HOST, nvram_safe_get(http_token), "1523603175860314113"); 
        headers = curl_slist_append(headers, "product: base");
    	curl_slist_append(headers, lpbuf);
    }
#endif
    curl = curl_easy_init();
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"url = [%s].\n",url);
	curl_version_info_data *info = curl_version_info(CURLVERSION_NOW);
	if (info->features&CURL_VERSION_ASYNCHDNS)
	{
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "ares enabled\n");
	} 
	else
	{
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "ares NOT enabled\n");
	}
    if (curl) 
    {
        if (file_exists(TMP_FILE))
		{
			remove(TMP_FILE);
		}
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, TMP_FILE);
		//curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1);
   		//curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 5);
 #ifdef HAVE_FF3720200314Q0LX_WX
        if(isadd)
        {
       		curl_easy_setopt(curl, CURLOPT_HEADER, 1); 
       		curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers); 
        }
 #endif
    	curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS, 30000);
        res = curl_easy_perform(curl);
        //unsigned char tocode[64] = "UTF-8";
        if (CURLE_OK == res) 
	    {
            char *ct;
            res = curl_easy_getinfo(curl, CURLINFO_CONTENT_TYPE, &ct);
		    if ((CURLE_OK == res) && ct)
		    {
				//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"We received Content-Type: %s\n", ct);
		    }
            FILE *fp = NULL;
            fp = fopen(TMP_FILE, "r");
            
            if (fp) 
		    {
	            fread(src_html, HTML_BUFFER_SIZE, 1, fp);   
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"resp data = %s[len = %d]\n",src_html, strlen(src_html));
				nvram_set("get_key_ok", "1");
				fclose(fp);
				unlink(TMP_FILE);
            }
        }
		else
		{
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"res = %d.\n",res);
		}
        curl_easy_cleanup(curl);
    }
    #ifdef HAVE_FF3720200314Q0LX_WX
    curl_slist_free_all(headers);
    #endif
	return src_html;
}

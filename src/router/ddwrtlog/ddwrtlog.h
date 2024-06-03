#ifndef LOG_H_INCLUDED
#define LOG_H_INCLUDED
#define LOG3
typedef enum
{
    EID_INVALID=0,
    EID_HTTPD,
    EID_PPPOE,
    EID_PPPD,
    EID_IPTABLES_STANDALONE
}EntityId;

typedef enum
{
    LOG_LEVEL_INVALID = -1,
    LOG_LEVEL_ERR = 0,
    LOG_LEVEL_NOTICE = 1,
    LOG_LEVEL_DEBUG = 2
}LogLevel;

typedef enum
{
    LOG_DEST_STDERR = 1,
    LOG_DEST_SYSLOG = 2,
    LOG_DEST_TELNET =3
}LogDestination;


typedef struct
{
    EntityId eid;
    char *name;
    char *nvram_name;
}EntityInfo;
#define LOG_LEVEL_NUM 3
#define LOG_HDRMASK_APPNAME 0x0001
#define LOG_HDRMASK_LEVEL 0x0002
#define LOG_HDRMASK_TIMESTAMP 0x0004
#define LOG_HDRMASK_LOCATION 0x0008

#define DEFAULT_LOG_LEVEL LOG_LEVEL_ERR
#define DEFAULT_LOG_DESTINATION LOG_DEST_STDERR
#define DEFAULT_LOG_HEADER_MASK (LOG_HDRMASK_APPNAME | LOG_HDRMASK_LEVEL | LOG_HDRMASK_TIMESTAMP | LOG_HDRMASK_LOCATION)

#ifdef LOG0
#define logError(args...)
#define logNotice(args...)
#define logDebug(args...)
#endif

#ifdef LOG3
#define logError(args...) logLog(LOG_LEVEL_ERR, __FUNCTION__, __LINE__, args)
#define logNotice(args...) logLog(LOG_LEVEL_NOTICE, __FUNCTION__, __LINE__, args)
#define logDebug(args...) logLog(LOG_LEVEL_DEBUG, __FUNCTION__, __LINE__, args)
#endif

void logLog(LogLevel level, const char *func, int lineNum, const char *pFmt, ...);

int  logInit(EntityId eid);

void logSetLevel(LogLevel level);

void logSetDestination(LogDestination dest);

void logSetHeaderMask(int headerMask);

int  logNvramSetLevel(char *programName, char *logLevel);

void setLastestLevel(void);
#define MAX_LOG_LINE_LENGTH 512


#endif // LOG_H_INCLUDED

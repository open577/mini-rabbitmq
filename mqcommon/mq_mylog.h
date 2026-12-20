#ifndef _M_LOG_
#define _M_LOG_

#include <iostream>
#include <ctime>

namespace mymq
{
#define DBG_LEVEL 0
#define INF_LEVEL 1
#define ERR_LEVEL 2
#define DEFAULT_LEVEL DBG_LEVEL
#define LOG(lev_str, level, format, ...)                                                              \
    {                                                                                                 \
        if (level >= DEFAULT_LEVEL)                                                                    \
        {                                                                                             \
            time_t now = time(nullptr);                                                               \
            struct tm *tm = localtime(&now);                                                          \
            char buf[32];                                                                             \
            const char *fmt = "%H:%M:%S";                                                             \
            strftime(buf, sizeof(buf) - 1, fmt, tm);                                                  \
            printf("[%s][%s][%s:%d]\t" format "\n", lev_str, buf, __FILE__, __LINE__, ##__VA_ARGS__); \
        }                                                                                             \
    }

#define DLOG(format, ...) LOG("DEBUGE", DBG_LEVEL, format, ##__VA_ARGS__)
#define ILOG(format, ...) LOG("INFO", INF_LEVEL, format, ##__VA_ARGS__)
#define ELOG(format, ...) LOG("ENFO", ERR_LEVEL, format, ##__VA_ARGS__)
}

#endif

#ifndef _M_SQL_
#define _M_SQL_
#include "mq_mylog.h"

#include <iostream>
#include <sqlite3.h>
#include <string>

namespace mymq
{
    class SQLite
    {
    public:
        typedef int (*CallBack)(void *, int, char **, char **);
        SQLite(const std::string &dbname) : _sqlite(nullptr), _dbname(dbname)
        {
            open();
        }

        bool open(int safe_leve = SQLITE_OPEN_FULLMUTEX) // 串行化
        {
            int ret = sqlite3_open_v2(_dbname.c_str(), &_sqlite, SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE | safe_leve, nullptr);
            if (ret != SQLITE_OK)
            {
                ELOG("数据库 %s 创建或打开失败：错误原因：%s", _dbname.c_str(), sqlite3_errmsg(_sqlite));
                return false;
            }
            return true;
        }

        bool exce(const std::string &sql, CallBack cb, void *ags)
        {
            int ret = sqlite3_exec(_sqlite, sql.c_str(), cb, ags, nullptr);
            if (ret != SQLITE_OK)
            {
                ELOG("数据库命令 %s 执行失败：%s", sql.c_str(), sqlite3_errmsg(_sqlite));
                return false;
            }
            DLOG("命令执行成功");
            return true;
        }

        void close()
        {
            sqlite3_close_v2(_sqlite);
        }

    private:
        sqlite3 *_sqlite;
        std::string _dbname;
    };
}

#endif

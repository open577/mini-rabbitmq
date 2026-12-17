#include <iostream>
#include <sqlite3.h>
#include <string>

class SQLite
{
public:
    typedef int (*CallBack)(void *, int, char **, char **);
    SQLite(const std::string &dbname) : _sqlite(nullptr), _dbname(dbname)
    {
    }

    bool open(int safe_leve = SQLITE_OPEN_FULLMUTEX) // 串行化
    {
        int ret = sqlite3_open_v2(_dbname.c_str(), &_sqlite, SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE | safe_leve, nullptr);
        if (ret != SQLITE_OK)
        {
            std::cout << "数据库 " << _dbname << " 创建或打开失败：" << std::endl;
            std::cout << "错误码：" << sqlite3_errmsg(_sqlite);
            return false;
        }
        return true;
    }

    bool exce(const std::string &sql, CallBack cb, void *ags)
    {
        int ret = sqlite3_exec(_sqlite, _dbname.c_str(), cb, ags, nullptr);
        if (ret != SQLITE_OK)
        {
            std::cout << "数据库命令 " << sql << " 执行失败：" << std::endl;
            std::cout << "错误码：" << sqlite3_errmsg(_sqlite);
            return false;
        }
        std::cout<<"命令执行成功"<<std::endl;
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

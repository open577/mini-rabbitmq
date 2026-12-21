#pragma once
#include "../mqcommon/mq_mylog.h"
#include "../mqcommon/mq_sqlite.h"
#include "../mqcommon/mes.pb.h"
#include "../mqcommon/mq_split.h"
#include "../mqcommon/mq_file.h"

#include <unordered_map>
#include <mutex>
#include <vector>
#include <string>
#include <memory>
#include <sstream>

namespace mymq
{
    struct Exchange
    {
        using ptr = std::shared_ptr<Exchange>;
        Exchange(const std::string &name, const std::string &type, bool durable, bool auto_delete, std::unordered_map<std::string, std::string> &args)
            : _name(name), _type(type), _durable(durable), _auto_delete(auto_delete), _args(args) {}

        // args存储键值对，在存储数据库的时候，会组织一个格式字符串进行存储 key=val&key=val....
        // 内部解析str_args字符串，将内容存储到成员中
        void setArgs(const std::string args)
        {
            // key=val&key=val&
            std::vector<std::string> strtable;
            Split::split(args, "&", strtable);
            for (int i = 0; i < strtable.size(); i++)
            {
                auto pos = strtable[i].find('=');
                std::string left = strtable[i].substr(0, pos);
                std::string right = strtable[i].substr(pos + 1);

                _args.insert(make_pair(left, right));
            }
        }
        std::string getArgs()
        {
            std::string res;
            for (auto it = _args.begin(); it != _args.end(); it++)
            {
                res += it->first + '=' + it->second + '&';
            }
            return res;
        }
        std::string _name;
        std::string _type;
        bool _durable;
        bool _auto_delete;
        std::unordered_map<std::string, std::string> _args;
    };

    using Exchangemap = std::unordered_map<std::string, Exchange::ptr>;
    class ExchangeMapper
    {
        ExchangeMapper(const std::string &db_name) : _sql_helper(db_name)
        {
            std::string path = File::parentdir(db_name);
            // 先创建文件夹
            File::createdir(path);

            // 创建文件
            File::createfile(db_name);
            // 创建表
            cerateTable();
        }

        bool cerateTable()
        {
            #define CREATE_TABLE "create table if not exists exchange_table(\
                                    name varchar(32) primary key, \
                                    type int, \
                                    durable int, \
                                    auto_delete int, \
                                    args varchar(128));"
            bool result=_sql_helper.exce(CREATE_TABLE,nullptr,nullptr);
            if(result==false)
            {
                ELOG("%s","创建交换机表失败");
                abort();//直接异常退出程序
            }
            return true;
        } 
        bool removeTable()
        {
            #define DROP_TABLE "drop table if exists exchange_table;"
                bool ret = _sql_helper.exce(DROP_TABLE, nullptr, nullptr);
                if (ret == false) {
                    DLOG("删除交换机数据库表失败！！");
                    abort();
                }
            return true;
        }
        bool remove(const std::string &exchange)
        {
            std::stringstream ss;
            ss << "delete from exchange_table where name=";
            ss << "'" << exchange << "';";
            bool result=_sql_helper.exce(ss.str(), nullptr, nullptr);
            if(result==false)
            {
                DLOG("删除表中数据%s 时失败",exchange);
                return false;
            }
            return true;
        }

        static int selectCallback(void *ags, int colum, char **rows, char **felds)
        {
            Exchangemap *exchange=(Exchangemap *)ags;
            auto result=std::make_shared<Exchange>();
            result->_name=rows[0];
            result->_type=std::stoi(rows[1]);
            result->_durable=std::stoi(rows[2]);
            result->_auto_delete=rows[3];

            
            if(rows[4]) 
                result->setArgs(rows[4]);
            exchange->insert(std::make_pair(result->_name,result));
            return 0;
        }
        Exchangemap recovery()
        {
            Exchangemap result;
            std::string sql = "select name, type, durable, auto_delete, args from exchange_table;";
            _sql_helper.exce(sql, selectCallback, &result);
            return result;
        }
        bool insert(Exchange::ptr exchange)
        {
            std::stringstream ss;
            ss<<"insert into exchange_table(";
            ss<<"'"<<exchange->_name<<"',";
            ss<<exchange->_type<<",";
            ss<<exchange->_auto_delete<<",";
            ss<<"'"<<exchange->getArgs()<<"');";

            bool result=_sql_helper.exce(ss.str(), nullptr, nullptr);
            if(result==false)
            {
                DLOG("向表中添加数据：%s失败",exchange->getArgs());
                return false;
            }
            return true;
            
        }
        SQLite _sql_helper;
    };

    class ExchangeManager
    {
        using ptr = std::shared_ptr<ExchangeManager>;
        ExchangeManager(const std::string &db_name);
        void declearExchange() {};
        bool deleteExchange(const std::string &exchange);
        std::shared_ptr<ExchangeManager> getexchaneg(ExchangeManager::ptr);
        size_t size();
        void clear();

    private:
        std::mutex _mutex;
        Exchange _exchange;
        ExchangeMapper _exchangemapper;
    };
}

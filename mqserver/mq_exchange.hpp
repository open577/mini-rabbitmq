#ifndef _MQ_EXCH_
#define _MQ_EXCH_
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
        Exchange() {}

        using ptr = std::shared_ptr<Exchange>;
        Exchange(const std::string &name, ExchangeType &type, bool durable, bool auto_delete,
                //  const google::protobuf::Map<std::string, std::string> &args)
                const std::unordered_map<std::string,std::string>  args
            )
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

                _args[left] = right;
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
        ExchangeType _type;
        bool _durable;
        bool _auto_delete;
        std::unordered_map<std::string, std::string> _args;
        // google::protobuf::Map<std::string, std::string> _args;
    };

    using Exchangemap = std::unordered_map<std::string, Exchange::ptr>;
    class ExchangeMapper
    {
    public:
        ExchangeMapper(const std::string &db_name) : _sql_helper(db_name)
        {
            std::string path = File::parentdir(db_name);
            // 先创建文件夹
            File::createdir(path);

            _sql_helper.open();
            // 创建文件
            // File::createfile(db_name);
            // 创建表
            cerateTable();
        }

        bool cerateTable()
        {
            // #define CREATE_TABLE "create table if not exists exchange_table(\
            //                                     name varchar(32) primary key, \
            //                                     type int, \
            //                                     durable int, \
            //                                     auto_delete int, \
            //                                     args varchar(128));"
            const std::string sql = "create table if not exists exchange_table(name varchar(32),type int,auto_delete int,args varchar(128));";
            // bool result = _sql_helper.exce(CREATE_TABLE, nullptr, nullptr);
            bool result = _sql_helper.exce(sql.c_str(), nullptr, nullptr);
            if (result == false)
            {
                ELOG("%s", "创建交换机表失败");
                abort(); // 直接异常退出程序
            }
            return true;
        }
        bool removeTable()
        {
#define DROP_TABLE "drop table if exists exchange_table;"
            bool ret = _sql_helper.exce(DROP_TABLE, nullptr, nullptr);
            if (ret == false)
            {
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
            bool result = _sql_helper.exce(ss.str(), nullptr, nullptr);
            if (result == false)
            {
                DLOG("删除表中数据%s 时失败", exchange.c_str());
                return false;
            }
            return true;
        }

        static int selectCallback(void *ags, int colum, char **rows, char **felds)
        {
            Exchangemap *exchange = (Exchangemap *)ags;
            auto result = std::make_shared<Exchange>();
            result->_name = rows[0];
            result->_type = (ExchangeType)std::stoi(rows[1]);
            result->_durable = std::stoi(rows[2]);
            result->_auto_delete = rows[3];

            if (rows[4])
                result->setArgs(rows[4]);
            exchange->insert(std::make_pair(result->_name, result));
            return 0;
        }
        Exchangemap recovery()
        {
            Exchangemap result;
            std::string sql = "select name, type, auto_delete, args from exchange_table;";
            _sql_helper.exce(sql, selectCallback, &result);
            return result;
        }
        bool insert(Exchange::ptr exchange)
        {
            std::stringstream ss;
            ss << "insert into exchange_table values(";
            ss << "'" << exchange->_name << "',";
            ss << exchange->_type << ",";
            ss << exchange->_auto_delete << ",";
            ss << "'" << exchange->getArgs() << "');";

            bool result = _sql_helper.exce(ss.str(), nullptr, nullptr);
            if (result == false)
            {
                DLOG("向表中添加数据：%s失败", exchange->getArgs().c_str());
                return false;
            }
            return true;
        }
        SQLite _sql_helper;
    };

    class ExchangeManager
    {
    public:
        using ptr = std::shared_ptr<ExchangeManager>;
        ExchangeManager(const std::string &db_name) : _mapper(db_name)
        {
            _exchange = _mapper.recovery();
        }
        bool declearExchange(const std::string &name,
                             mymq::ExchangeType type,
                             bool durable,
                             bool auto_delete,
                            //google::protobuf::Map<std::string, std::string> &args)
                            std::unordered_map<std::string,std::string> args
                        )

        {
            std::lock_guard<std::mutex> lock(_mutex);
            auto it = _exchange.find(name);
            if (it != _exchange.end())
            {
                return false;
            }
            std::shared_ptr<Exchange> exchange = std::make_shared<Exchange>(name, type, durable, auto_delete, args);
            if (durable == true)
            {
                bool ret = _mapper.insert(exchange);
                if (ret == false)
                    return false;
            }
            _exchange.insert(std::make_pair(exchange->_name, exchange));
            return true;
        }
        bool deleteExchange(const std::string &exchange)
        {
            std::lock_guard<std::mutex> lock(_mutex);
            auto it = _exchange.find(exchange);
            if (it == _exchange.end())
            {
                DLOG("%s该交换机不存在,删除失败", exchange.c_str());
                return false;
            }
            if (it->second->_durable == true)
                _mapper.remove(exchange);
            _exchange.erase(exchange);
            return true;
        }
        Exchange::ptr getexchaneg(const std::string &exchange)
        {
            std::lock_guard<std::mutex> lock(_mutex);
            auto it = _exchange.find(exchange);
            if (it == _exchange.end())
            {
                DLOG("%s该交换机不存在,无法获得该交换机信息", exchange.c_str());
                return Exchange::ptr();
            }
            return it->second;
        }
        size_t size()
        {
            std::lock_guard<std::mutex> lock(_mutex);
            return _exchange.size();
        }
        void clear()
        {
            std::lock_guard<std::mutex> lock(_mutex);
            _mapper.removeTable();
            _exchange.clear();
        }

        bool exists(const std::string &ename)
        {
            auto it=_exchange.find(ename);
            if(it==_exchange.end())
                return false;
            return true;
        }

    private:
        std::mutex _mutex;
        Exchangemap _exchange;
        ExchangeMapper _mapper;
    };

}
#endif
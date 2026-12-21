#pragma once
#include "../mqcommon/mq_mylog.h"
#include "../mqcommon/mq_sqlite.h"

#include <unordered_map>
#include <mutex>
#include <vector>
#include <string>
#include <memory>

namespace mymq
{
    struct Exchange
    {
        using ptr=std::shared_ptr<Exchange>;
        Exchange(const std::string &name, const std::string &type, bool durable, bool auto_delete,std::unordered_map<std::string, std::string> &args)
            : _name(name), _type(type), _durable(durable), _auto_delete(auto_delete), _args(args) {}

        void setArgs(const std::string args);
        std::string getArgs();
        std::string _name;
        std::string _type;
        bool _durable;
        bool _auto_delete;
        std::unordered_map<std::string, std::string> _args;
    };

    class ExchangeMapper
    {
        ExchangeMapper(const std::string &db_name):_sql_helper(db_name){}

        bool cerateTable();
        bool removeTable();
        bool remove(const std::string &exchange);
        bool recovery();
        bool insert(Exchange::ptr exchange);
        SQLite _sql_helper;
    };

    class ExchangeManager
    {
        using ptr=std::shared_ptr<ExchangeManager>;
        ExchangeManager(const std::string &db_name);
        void declearExchange(){};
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


#ifndef _MQ_BIND_
#define _MQ_BIND_
#include "../mqcommon/mq_sqlite.h"
#include "../mqcommon/mq_file.h"
#include "../mqcommon/mq_mylog.h"
#include "../mqcommon/mq_split.h"

#include <iostream>
#include <string>
#include <memory>
#include <unordered_map>
#include <sstream>
#include <cassert>
#include <mutex>

namespace mymq
{
    class Binding
    {

    public:
        using ptr = std::shared_ptr<Binding>;
        Binding(const std::string &exchange_name, const std::string &queue_name, const std::string &binding_key)
            : _exchange_name(exchange_name), _queue_name(queue_name), _binding_key(binding_key)
        {
        }

        // private:
        std::string _exchange_name;
        std::string _queue_name;
        std::string _binding_key;
    };

    using MsgQueueBindingMap = std::unordered_map<std::string, Binding::ptr>;
    using BindingMap = std::unordered_map<std::string, MsgQueueBindingMap>;

    class BindingMapper
    {
    public:
        BindingMapper(const std::string &name) : _sql_helper(name)
        {
            std::string path = File::parentdir(name);
            File::createdir(path);
            _sql_helper.open();
            // File::createfile(name);
            createTable();
        }

        void createTable()
        {
            const std::string sql = "create table if not exists binding_table(exchange_name varchar(32),msgqueue_name varchar(32),binding_key varchar(128));";
            assert(_sql_helper.exce(sql, nullptr, nullptr));
        }

        void removeTable()
        {
            const std::string sql = "drop table if exists binding_table";
            assert(_sql_helper.exce(sql, nullptr, nullptr));
        }

        bool insert(Binding::ptr &bind)
        {
            std::stringstream ss;
            ss << "insert into binding_table values(";
            ss << "'" << bind->_exchange_name << "',";
            ss << "'" << bind->_queue_name << "',";
            ss << "'" << bind->_binding_key << "');";
            return _sql_helper.exce(ss.str(), nullptr, nullptr);
        }

        void remove(const std::string &exname, const std::string &quename)
        {
            std::stringstream ss;
            ss << "delete from binding_table where exchange_name= '";
            ss << exname << "' and msgqueue_name= '";
            ss << quename << "';";
            _sql_helper.exce(ss.str(), nullptr, nullptr);
        }

        void removeExchangeBindings(const std::string &ename)
        {
            // delete from binding_table where exchange_name='';
            std::stringstream sql;
            sql << "delete from binding_table where ";
            sql << "exchange_name='" << ename << "';";
            _sql_helper.exce(sql.str(), nullptr, nullptr);
        }
        void removeMsgQueueBindings(const std::string &qname)
        {
            std::stringstream sql;
            sql << "delete from binding_table where ";
            sql << "msgqueue_name='" << qname << "';";
            _sql_helper.exce(sql.str(), nullptr, nullptr);
        }

        BindingMap recovery()
        {
            BindingMap result;
            // select exchange_name, msgqueue_name, binding_key from binding_table;
            std::string sql = "select exchange_name, msgqueue_name, binding_key from binding_table;";
            _sql_helper.exce(sql, selectCallback, &result);
            return result;
        }

    private:
        static int selectCallback(void *args, int coulm, char **rows, char **field)
        {
            BindingMap *result = (BindingMap *)args;
            Binding::ptr bind = std::make_shared<Binding>(rows[0], rows[1], rows[2]);
            MsgQueueBindingMap &qmap = (*result)[bind->_exchange_name];
            qmap.insert(std::make_pair(bind->_exchange_name, bind));
            return 0;
        }

    private:
        SQLite _sql_helper;
    };

    class BindingManager
    {
    public:
        using ptr = std::shared_ptr<BindingManager>;
        BindingManager(const std::string &dbname) : _mapper(dbname)
        {
            _bindings = _mapper.recovery();
        }

        bool bind(const std::string &ename, const std::string &qname, const std::string &key, bool durable)
        {
            std::unique_lock<std::mutex> lock(_mutex);
            auto it = _bindings.find(ename);
            if (it != _bindings.end() && it->second.find(qname) != it->second.end())
                return true;
            Binding::ptr bind = std::make_shared<Binding>(ename, qname, key);
            if (durable == true)
            {
                if (!_mapper.insert(bind))
                {
                    DLOG("新增队列失败");
                    return false;
                }
            }
            MsgQueueBindingMap &binding = _bindings[ename];
            // binding[qname]=bind;
            binding.insert(std::make_pair(qname, bind));
            return true;
        }

        void unBind(const std::string &ename, const std::string &qname)
        {
            std::unique_lock<std::mutex> lock(_mutex);
            auto eit = _bindings.find(ename);
            if (eit == _bindings.end())
                return;
            auto qit = eit->second.find(qname);
            if (qit == eit->second.end())
                return;
            _mapper.remove(ename, qname);
            _bindings[ename].erase(qname);
        }

        void removeExchangeBindings(const std::string &ename)
        {
            std::unique_lock<std::mutex> lock(_mutex);
            _mapper.removeExchangeBindings(ename);
            _bindings.erase(ename);
        }

        void removeMsgBingings(const std::string &qname)
        {
            _mapper.removeMsgQueueBindings(qname);
            for (auto it = _bindings.begin(); it != _bindings.end(); it++)
            {
                it->second.erase(qname);
            }
        }

        MsgQueueBindingMap getExchangeBindings(const std::string &ename)
        {
            std::unique_lock<std::mutex> lock(_mutex);
            auto eit = _bindings.find(ename);
            if (eit == _bindings.end())
            {
                return MsgQueueBindingMap();
            }
            return eit->second;
        }

        Binding::ptr getBinding(const std::string &ename, const std::string &qname)
        {
            std::unique_lock<std::mutex> lock(_mutex);
            auto eit = _bindings.find(ename);
            if (eit == _bindings.end())
            {
                return Binding::ptr();
            }
            auto qit = eit->second.find(qname);
            if (qit == eit->second.end())
            {
                return Binding::ptr();
            }
            return qit->second;
        }

        bool exists(const std::string &ename, const std::string &qname)
        {
            std::unique_lock<std::mutex> lock(_mutex);
            auto eit = _bindings.find(ename);
            if (eit == _bindings.end())
            {
                return false;
            }
            auto qit = eit->second.find(qname);
            if (qit == eit->second.end())
            {
                return false;
            }
            return true;
        }
        size_t size() // 所有消息队列个数（每一个交换机里面有多个消息队列）
        {
            size_t total_size = 0;
            std::unique_lock<std::mutex> lock(_mutex);
            for (auto start = _bindings.begin(); start != _bindings.end(); ++start)
            {
                total_size += start->second.size();
            }
            return total_size;
        }
        void clear()
        {
            std::unique_lock<std::mutex> lock(_mutex);
            _mapper.removeTable();
            _bindings.clear();
        }

    private:
        std::mutex _mutex;
        BindingMap _bindings;
        BindingMapper _mapper;
    };
}
#endif
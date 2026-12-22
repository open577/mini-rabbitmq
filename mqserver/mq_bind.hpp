#include "../mqcommon/mq_sqlite.h"
#include "../mqcommon/mq_file.h"
#include "../mqcommon/mq_mylog.h"
#include "../mqcommon/mq_split.h"

#include <iostream>
#include <string>
#include <memory>
#include <unordered_map>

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

    private:
        std::string _exchange_name;
        std::string _queue_name;
        std::string _binding_key;
    };

    using MsgQueueBindingMap = std::unordered_map<std::string, Binding::ptr>;
    using BindingMap = std::unordered_map<std::string, MsgQueueBindingMap>;

    class BindingMapper
    {
    public:
        BindingMapper(const std::string &name):_sql_helper(name)
        {
            std::string path=File::parentdir(name);
            File::createdir(path);
            File::createdir(name);
            createTable();
        }

        void createTable()
        {
            const std::string sql="create table if not exists binding_table(exchange_name varchar(32),msgqueue_name varchar(32),binding_key varchar(128));)";
            assert()
        }

        
    private:
        SQLite _sql_helper;
    };

}

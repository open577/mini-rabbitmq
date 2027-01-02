#ifndef _MQ_QUEUE_
#define _MQ_QUEUE_
#include "../mqcommon/mes.pb.h"
#include "../mqcommon/mq_split.h"
#include "../mqcommon/mq_mylog.h"
#include "../mqcommon/mq_file.h"
#include "../mqcommon/mq_sqlite.h"

#include <string>
#include <unordered_map>
#include <sstream>
#include <memory>
#include <mutex>

namespace mymq
{
    class MsgQueue
    {
    public:
        using ptr = std::shared_ptr<MsgQueue>;

        // private:
        std::string _name;
        bool _durable;
        bool _exclusive; // 是否独占
        bool _auto_delete;
        std::unordered_map<std::string, std::string> _args;
        MsgQueue(){}
        MsgQueue(const std::string &name, bool durable, bool exclusive, bool auto_delete,
                 std::unordered_map<std::string, std::string> &args)
            : _name(name), _durable(durable), _exclusive(exclusive), _auto_delete(auto_delete),
              _args(args)
        {
        }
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
    };

    using QueueMap = std::unordered_map<std::string, MsgQueue::ptr>;
    class MsgQueueMapper
    {
    public:
        MsgQueueMapper(const std::string &db_name) : _sql_helper(db_name)
        {
            // 先获取文件的上一层路径
            std::string path = File::parentdir(db_name);
            // 创建文件路径
            File::createdir(path);
            _sql_helper.open();
            // 创建表
            // File::createfile(db_name);
            createTable();
        }

        void createTable()
        {
            std::string createtable = "create table if not exists queue_table(name varchar(32) primary key,durable int,exclusive int,auto_delete int,args varchar(128));";
            assert(_sql_helper.exce(createtable, nullptr, nullptr));
        }

        void removeTable()
        {
            std::string sql = "drop table if exists queue_table;";
            _sql_helper.exce(sql, nullptr, nullptr);
        }

        bool insert(MsgQueue::ptr &queue)
        {
            // insert into queue_table values('queue1', true, false, false, "k1=v1&k2=v2&");
            std::stringstream sql;
            sql << "insert into queue_table values(";
            sql << "'" << queue->_name << "', ";
            sql << queue->_durable << ", ";
            sql << queue->_exclusive << ", ";
            sql << queue->_auto_delete << ", ";
            sql << "'" << queue->getArgs() << "');";
            return _sql_helper.exce(sql.str(), nullptr, nullptr);
        }
        void remove(const std::string &name)
        {
            // delete from queue_table where name='queue1';
            std::stringstream sql;
            sql << "delete from queue_table where name=";
            sql << "'" << name << "';";
            _sql_helper.exce(sql.str(), nullptr, nullptr);
        }

        QueueMap recovery()
        {
            QueueMap result;
            const std::string sql = "select name,durable,exclusive,auto_delete,args from queue_table;";
            _sql_helper.exce(sql, selectCallback, &result);
            return result;
        }

    private:
        static int selectCallback(void *args, int colum, char **rows, char **field)
        {
            QueueMap *result=(QueueMap*)args;
            std::shared_ptr<MsgQueue> mes = std::make_shared<MsgQueue>();
            // 提取参数
            mes->_name = rows[0];
            mes->_durable = (bool)std::stoi(rows[1]);
            mes->_exclusive = (bool)std::stoi(rows[2]);
            mes->_auto_delete = (bool)std::stoi(rows[3]);
            if (rows[4])
                mes->setArgs(rows[4]);
            result->insert(std::make_pair(mes->_name, mes));
            return 0;
        }

    private:
        SQLite _sql_helper;
    };

    class MsgQueueManager
    {
    public:
        using ptr=std::shared_ptr<MsgQueueManager>;
        MsgQueueManager(const std::string &dbname) : _mapper(dbname)
        {
            _msg_queue = _mapper.recovery();
        }
        bool declearQueue(const std::string &name, bool durable, bool exclusive, bool auto_delete,
                          std::unordered_map<std::string, std::string> &args)
        {
            std::lock_guard<std::mutex> lock(_mutex);
            auto it = _msg_queue.find(name);
            if (it != _msg_queue.end())
            {
                return false;
            }
            MsgQueue::ptr msg = std::make_shared<MsgQueue>();
            msg->_name = name;
            msg->_durable = durable;
            msg->_exclusive = exclusive;
            msg->_auto_delete = auto_delete;
            msg->_args = args;

            if (durable == true)
            {
                if (!_mapper.insert(msg))
                    return false;
            }

            _msg_queue.insert(std::make_pair(msg->_name, msg));
            return true;
        }

        bool deleteQueue(const std::string &name)
        {
            std::lock_guard<std::mutex> lock(_mutex);
            auto it = _msg_queue.find(name);
            if (it == _msg_queue.end())
            {
                ILOG("%s 该队列不存在 无法进行删除",name.c_str());
                return false;
            }
            _msg_queue.erase(it);
            return true;
        }

        MsgQueue::ptr selectQueue(const std::string &name)
        {
            std::lock_guard<std::mutex> lock(_mutex);
            auto it = _msg_queue.find(name);
            if (it == _msg_queue.end())
            {
                ILOG("%s 该队列不存在",name.c_str());
                return MsgQueue::ptr();
            }
            return it->second;
        }

        size_t size()
        {
            std::lock_guard<std::mutex> lock(_mutex);
            return _msg_queue.size();
        }

        void clear()
        {
            std::lock_guard<std::mutex> lock(_mutex);
            _mapper.removeTable();
            _msg_queue.clear();
        }

        QueueMap allQueues() {
                std::unique_lock<std::mutex> lock(_mutex);
                return _msg_queue;
            }
        bool exists(const std::string &name)
        {
            std::unique_lock<std::mutex> lock(_mutex);
            auto it = _msg_queue.find(name);
            if (it == _msg_queue.end())
            {
                return false;
            }
            return true;
        }

    private:
        std::mutex _mutex;
        QueueMap _msg_queue;
        MsgQueueMapper _mapper;
    };
}
#endif
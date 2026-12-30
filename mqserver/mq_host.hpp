#ifndef _MQ_HOST_
#define _MQ_HOST_

#include "mq_exchange.hpp"
#include "mq_bind.hpp"
#include "mq_queue.hpp"
#include "mq_message.hpp"

namespace mymq
{
    class VirtualHost
    {
    public:
        VirtualHost(const std::string &basedir,const std::string &dbname);
        bool declarExchange(const std::string &name,
                             mymq::ExchangeType type,
                             bool durable,
                             bool auto_delete,
                             google::protobuf::Map<std::string, std::string> &args);
        void deleteExchange(const std::string &ename);
        void declarQueue(const std::string &name, bool durable, bool exclusive, bool auto_delete,
                          std::unordered_map<std::string, std::string> &args);
        void deleteQueue(const std::string &qname);
        bool bind(const std::string &ename,const std::string &qname,const std::string &key);
        void UnBind(const std::string &ename,const std::string &qname);
        MsgQueueBindingMap exchangeBindings(const std::string &ename);
        bool basicPublic(const std::string &qname, const BasicProperties *bp, const std::string &body, bool durable);
        Messageptr basicConsume(const std::string &qname);
        bool basicAck(const std::string &ename,const std::string &qname);
    private:
        ExchangeManager::ptr _emp;
        BindingManager::ptr _bmp;
        MsgQueueManager::ptr _mqmp;
        MessageManager::ptr _mmp;
    };
}

#endif
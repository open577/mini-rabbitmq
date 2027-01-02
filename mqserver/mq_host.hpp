#ifndef _MQ_HOST_
#define _MQ_HOST_

#include "mq_exchange.hpp"
#include "mq_bind.hpp"
#include "mq_queue.hpp"
#include "mq_message.hpp"

#include <memory>

namespace mymq
{
    class VirtualHost
    {
    public:
        using ptr=std::shared_ptr<VirtualHost>;
        VirtualHost(const std::string &honame, const std::string &basedir, const std::string &dbname)
            : _honame(honame), _emp(std::make_shared<ExchangeManager>(dbname)), _bmp(std::make_shared<BindingManager>(dbname)), _mqmp(std::make_shared<MsgQueueManager>(dbname)), _mmp(std::make_shared<MessageManager>(basedir))
        {
            QueueMap que = _mqmp->allQueues();
            for (auto &it : que)
            {
                _mmp->initQueueMessage(it.first);
            }
        }
        bool declarExchange(const std::string &name,
                            mymq::ExchangeType type,
                            bool durable,
                            bool auto_delete,
                            // 
                             std::unordered_map<std::string,std::string> args)
        {
            return _emp->declearExchange(name, type, durable, auto_delete, args);
        }
        bool deleteExchange(const std::string &ename)
        {
            _bmp->removeExchangeBindings(ename);
            return _emp->deleteExchange(ename);
        }
        bool declarQueue(const std::string &name, bool durable, bool exclusive, bool auto_delete,
                         std::unordered_map<std::string, std::string> &args)
        {
            _mmp->initQueueMessage(name);
            return _mqmp->declearQueue(name, durable, exclusive, auto_delete, args);
        }
        bool deleteQueue(const std::string &qname)
        {
            _mmp->destroyQueueMessage(qname);
            _bmp->removeMsgBingings(qname);
            return _mqmp->deleteQueue(qname);
        }
        bool bind(const std::string &ename, const std::string &qname, const std::string &key)
        {
            Exchange::ptr exchange = _emp->getexchaneg(ename);
            if (exchange.get() == nullptr)
            {
                DLOG("%s 该交换机不存在", ename.c_str());
                return false;
            }

            MsgQueue::ptr queue = _mqmp->selectQueue(qname);
            if (queue.get() == nullptr)
            {
                DLOG("%s 该队列不存在", qname.c_str());
                return false;
            }
            _bmp->bind(ename, qname, key, exchange->_durable && queue->_durable);
            return true;
        }
        void UnBind(const std::string &ename, const std::string &qname)
        {
            return _bmp->unBind(ename,qname);
        }
        MsgQueueBindingMap exchangeBindings(const std::string &ename)
        {
            return _bmp->getExchangeBindings(ename);
        }

        bool existsBinding(const std::string &ename,const std::string &qname)
        {
            return _bmp->exists(ename,qname);
        }
        bool existsExchange(const std::string ename)
        {
            return _emp->exists(ename);
        }

        bool existsQueue(const std::string &qname)
        {
            return _mqmp->exists(qname);
        }
        bool basicPublish(const std::string &qname, const BasicProperties *bp, const std::string &body, mymq::DeliveryMode durable)
        {
            MsgQueue::ptr msgque=_mqmp->selectQueue(qname);
            if(msgque.get()==nullptr)
            {
                DLOG("%s 该队列不存在",qname.c_str());
                return false;
            }
            _mmp->insert(qname,bp,body,durable);
            return true;
        }
        Messageptr basicConsume(const std::string &qname)
        {
            return _mmp->front(qname);
        }
        void basicAck(const std::string &ename, const std::string &qname)
        {
            return _mmp->ack(qname,ename);
        }

        void clear()
        {
            _emp->clear();
            _bmp->clear();
            _mqmp->clear();
            _mmp->clear();
        }

    private:
        const std::string _honame;
        ExchangeManager::ptr _emp;
        BindingManager::ptr _bmp;
        MsgQueueManager::ptr _mqmp;
        MessageManager::ptr _mmp;
    };
}

#endif
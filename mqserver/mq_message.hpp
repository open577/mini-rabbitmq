#ifndef _MQ_MES_
#define _MQ_MES_
#include "../mqcommon/mes.pb.h"
#include "../mqcommon/mq_split.h"
#include "../mqcommon/mq_mylog.h"
#include "../mqcommon/mq_file.h"
#include "../mqcommon/mq_sqlite.h"
#include "../mqcommon/mq_uuid.h"

#include <string>
#include <unordered_map>
#include <sstream>
#include <list>
#include <memory>
#include <mutex>

namespace mymq
{
    using Messageptr = std::shared_ptr<mymq::Message>;

#define DATA_FILE_END ".mqd"
#define TMP_FILR_END ".mqd.tmp"
    class MessageMapper
    {
        // MessageMapper() {}

    public:
        MessageMapper(const std::string &qname, std::string &basic_file)
            : _qname(qname)
        {
            std::string path = basic_file;
            if ((basic_file.back() != '/'))
            {
                basic_file.push_back('/');
            }
            _data_file = basic_file + qname + DATA_FILE_END;
            _data_file = basic_file + qname + TMP_FILR_END;
            if (File(basic_file).exists() == false)
            {
                assert(File::createdir(basic_file));
            }

            createMsgFile();
        }

        bool createMsgFile()
        {
            if (File(_data_file).exists())
            {
                return true;
            }

            if (File::createfile(_data_file))
            {
                ELOG("创建文件 数据管理文件 %s 失败", _data_file);
                return false;
            }

            return true;
        }

        bool removeMsgFile()
        {
            return (File::removefile(_data_file) && File::removedir(_tmp_file));
        }

        bool insert(Messageptr &msg)
        {
            return insert(_data_file, msg);
        }

        bool remove(Messageptr &msg)
        {
            msg->mutable_payload()->set_valid("0");
            std::string mes = msg->payload().SerializeAsString();
            if (mes.size() != msg->length())
            {
                ELOG("暂时不能向文件中写入数据，因为序列化后的消息长度和文件原数据长度不匹配");
                return false;
            }
            // 向文件中写入
            File helper(_data_file);
            bool ret = helper.write(mes.c_str(), msg->offset(), mes.size());
            if (ret == false)
            {
                ELOG("消息反序列化后向文件 %s 中写入失败", _data_file);
                return false;
            }
        }

        std::list<Messageptr> gc()
        {
            bool ret;
            std::list<Messageptr> result;
            ret = load(result);
            if (ret == false)
            {
                DLOG("加载有效数据失败！\n");
                return result;
            }
            // DLOG("垃圾回收，得到有效消息数量：%d", result.size());
            // 2. 将有效数据，进行序列化存储到临时文件中
            File::createfile(_tmp_file);
            for (auto &msg : result)
            {
                DLOG("向临时文件写入数据: %s", msg->payload().body().c_str());
                ret = insert(_tmp_file, msg);
                if (ret == false)
                {
                    DLOG("向临时文件写入消息数据失败！！");
                    return result;
                }
            }
            // DLOG("垃圾回收后，向临时文件写入数据完毕，临时文件大小: %ld", FileHelper(_tmpfile).size());
            // 3. 删除源文件
            ret = File::removefile(_data_file);
            if (ret == false)
            {
                DLOG("删除源文件失败！");
                return result;
            }
            // 4. 修改临时文件名，为源文件名称
            ret = File(_tmp_file).rename(_data_file);
            if (ret == false)
            {
                DLOG("修改临时文件名称失败！");
                return result;
            }
            // 5. 返回新的有效数据
            return result;
        }

    private:
        bool load(std::list<Messageptr> &result)
        {
            File data_file_helper(_data_file);
            size_t file_size = data_file_helper.size();
            size_t offeset = 0, msg_size;
            bool ret;
            while (offeset < file_size)
            {
                // 先读取长度字段
                ret = data_file_helper.read((char *)&msg_size, offeset, sizeof(size_t));
                if (ret == false)
                {
                    ELOG("从文件中读取数据字段长度时失败");
                    return false;
                }
                offeset += sizeof(size_t);
                // 读取正文消息
                std::string msg_body(msg_size, '\0');
                ret = data_file_helper.read(&msg_body[0], offeset, msg_size);
                if (ret == false)
                {
                    ELOG("读取正文时失败");
                    return false;
                }

                // 判断该消息是否是有效数据
                mymq::Messageptr ms = std::make_shared<Message>();
                ms->mutable_payload()->ParseFromString(msg_body);
                if (ms->payload().valid() == "0")
                {
                    DLOG("当前读取的消息无效");
                    continue;
                }
                offeset += msg_body.size();
                result.push_back(ms);
            }
            return true;
        }
        bool insert(const std::string &filename, Messageptr &message)
        {
            // 先将消息进行序列化 然后再写入文件  最后要同步内存
            std::string mes = message->payload().SerializeAsString();
            File helper(filename);
            size_t filesize = helper.size();
            size_t meslen = mes.size();

            // 4字节长度字段
            bool ret = helper.write((char *)&meslen, filesize, sizeof(size_t));
            if (ret == false)
            {
                ELOG("写入文件 %s 失败", _data_file);
                return false;
            }
            // 正文内容
            ret = helper.write(mes.c_str(), filesize + sizeof(size_t), meslen);
            if (ret == false)
            {
                ELOG("正文写入文件失败");
                return false;
            }

            // 同步内存
            filesize += 4;
            message->set_offset(filesize);
            message->set_length(mes.size());
            return true;
        }
        std::string _qname;
        std::string _data_file;
        std::string _tmp_file;
    };

    class QueueMessage
    {
    public:
        using ptr = std::shared_ptr<QueueMessage>;
        QueueMessage(std::string &basedir, const std::string &qname)
            : _qname(qname), _valid_count(0), _total_count(0), _mapper(qname, basedir)
        {
        }

        bool recovery()
        {
            std::lock_guard<std::mutex> lock(_mutex);
            _mes = _mapper.gc();
            for (auto mes : _mes)
            {
                // 将从文件中读取到数据添加到持久化消息表中
                _durable_mes.insert(std::make_pair(mes->payload().properties().id(), mes));
            }
            _valid_count = _total_count = _mes.size();
            return true;
        }
        bool insert(const BasicProperties *bp, const std::string &body, bool durable)
        {
            Messageptr mes = std::make_shared<Message>();
            mes->mutable_payload()->set_body(body);
            DeliveryMode mode = durable ? bp->delivery_mode() : DeliveryMode::UNDURABLE;

            if (bp != nullptr)
            {
                mes->mutable_payload()->mutable_properties()->set_id(bp->id());
                mes->mutable_payload()->mutable_properties()->set_delivery_mode(mode);
                mes->mutable_payload()->mutable_properties()->set_routing_key(bp->routing_key());
            }

            else
            {
                mes->mutable_payload()->mutable_properties()->set_id(Uuid::uuid());
                mes->mutable_payload()->mutable_properties()->set_delivery_mode(mode);
                mes->mutable_payload()->mutable_properties()->set_routing_key("");
            }

            std::lock_guard<std::mutex> lock(_mutex);
            // 判断消息是否需要持久化
            if (mes->payload().properties().delivery_mode())
            {
                mes->mutable_payload()->set_valid('1');
            }

            bool ret = _mapper.insert(mes);
            if (ret == false)
            {
                ELOG("消息持久化失败");
                return false;
            }

            _valid_count++;
            _total_count++;
            _durable_mes.insert(std::make_pair(mes->payload().properties().id(), mes));
            return true;
        }
        // 删除后判断是否要进行垃圾回收
        bool remove(const std::string &msg_id)
        {
            std::lock_guard<std::mutex> lock(_mutex);
            auto it = _waitack_mes.find(msg_id);
            if (it == _waitack_mes.end())
            {
                DLOG("没有找到要删除的消息id：%s", msg_id.c_str());
                return true;
            }

            // 检查消息是否是持久化信息
            if (it->second->payload().properties().delivery_mode() == DeliveryMode::DURABLE)
            {
                _durable_mes.erase(msg_id);
                _valid_count--;
                _mapper.remove(it->second);
                // 判断是否要进行垃圾回收
                gc();
            }
            _waitack_mes.erase(msg_id);
            return true;
        }
        Messageptr front()
        {
            std::lock_guard<std::mutex> lock(_mutex);
            if (_mes.size() == 0)
            {
                return Messageptr();
            }

            Messageptr mes = _mes.front();
            _mes.pop_front();
            _waitack_mes.insert(std::make_pair(mes->payload().properties().id(), mes));
            return mes;
        }
        size_t push_count() // 待推送消息数量
        {
            std::lock_guard<std::mutex> lock(_mutex);
            return _mes.size();
        }
        size_t total_count() // 全部消息数量
        {
            std::lock_guard<std::mutex> lock(_mutex);
            return _total_count;
        }
        size_t durable_count() // 可持久化消息数量
        {
            std::lock_guard<std::mutex> lock(_mutex);
            return _durable_mes.size();
        }
        size_t waitack_count() // 待确认消息数量
        {
            std::lock_guard<std::mutex> lock(_mutex);
            return _waitack_mes.size();
        }
        void clear() // 清除所有消息
        {
            std::lock_guard<std::mutex> lock(_mutex);
            _mapper.removeMsgFile();
            _mes.clear();
            _durable_mes.clear();
            _waitack_mes.clear();
            _total_count = 0;
            _valid_count = 0;
        }

        size_t getable()
        {
            return _mes.size();
        }

    private:
        // 消息总量大于2000并且有效消息占比小于百分之50进行垃圾回收
        bool GcCheck()
        {
            if (_total_count >= 2000 && (_valid_count / _total_count) * 100 < 50)
                return true;
            return false;
        }
        void gc()
        {
            // 1. 进行垃圾回收，获取到垃圾回收后，有效的消息信息链表
            if (GcCheck() == false)
                return;
            std::list<Messageptr> msgs = _mapper.gc();
            for (auto &msg : msgs)
            {
                auto it = _durable_mes.find(msg->payload().properties().id());
                if (it == _durable_mes.end())
                {
                    DLOG("垃圾回收后，有一条持久化消息，在内存中没有进行管理!");
                    _mes.push_back(msg); /// 做法：重新添加到推送链表的末尾
                    _durable_mes.insert(std::make_pair(msg->payload().properties().id(), msg));
                    continue;
                }
                // 2. 更新每一条消息的实际存储位置
                it->second->set_offset(msg->offset());
                it->second->set_length(msg->length());
            }
            // 3. 更新当前的有效消息数量 & 总的持久化消息数量
            _valid_count = _total_count = msgs.size();
        }

    private:
        std::mutex _mutex;
        std::string _qname;
        size_t _valid_count; // 持久化有效信息消息个数
        size_t _total_count; // 所有持久化消息个数     //两者结合  确定持久化消息中有效消息占比  然后进行垃圾回收
        MessageMapper _mapper;
        std::list<Messageptr> _mes;                               // 待推送消息
        std::unordered_map<std::string, Messageptr> _durable_mes; // 持久化消息hash
        std::unordered_map<std::string, Messageptr> _waitack_mes; // 待确认消息hash
    };

    class MessageManager
    {
    public:
        using ptr = std::shared_ptr<MessageManager>;
        MessageManager(std::string &basdir) : _basdir(basdir) {}
        void clear()
        {
            std::lock_guard<std::mutex> lock(_mutex);
            for (auto &mes : _queue_mes)
            {
                mes.second->clear();
            }
        }

        void initQueueMessage(const std::string &qname)
        {
            QueueMessage::ptr mes;
            { // 防止锁等待时间太长
                std::lock_guard<std::mutex> lock(_mutex);
                auto it = _queue_mes.find(qname);
                if (it != _queue_mes.end())
                    return;
                mes = std::make_shared<QueueMessage>(qname);
                _queue_mes.insert(std::make_pair(qname, mes));
            }
            mes->recovery();
        }

        void destroyQueueMessage(const std::string &qname)
        {
            QueueMessage::ptr mes;
            {
                std::lock_guard<std::mutex> lock(_mutex);
                auto it = _queue_mes.find(qname);
                if (it == _queue_mes.end())
                    return;
                mes = it->second;
            }
            mes->clear();
        }

        bool insert(const std::string &qname, const BasicProperties *bp, const std::string &body, bool durable)
        {
            QueueMessage::ptr mes;
            {
                std::lock_guard<std::mutex> lock(_mutex);
                auto it = _queue_mes.find(qname);
                if (it == _queue_mes.end())
                {
                    ELOG("向数据库 %s 中添加数据失败，该数据库不存在", qname.c_str());
                    return false;
                }
                mes = it->second;
            }

            return mes->insert(bp, body, durable);
        }

        Messageptr front(const std::string &qname)
        {
            Messageptr mes = std::make_shared<Message>();
            {
                auto it = _queue_mes.find(qname);
                if (it == _queue_mes.end())
                {
                    ELOG("没有找到队列:%s", qname.c_str());
                    return Messageptr();
                }
                mes = it->second->front();
            }
            return mes;
        }

        void ack(const std::string &qname, const std::string &msg_id)
        {
            QueueMessage::ptr mes;
            {
                std::lock_guard<std::mutex> lock(_mutex);
                auto it = _queue_mes.find(qname);
                if (it == _queue_mes.end())
                {
                    ELOG("没有找到队列:%s", qname.c_str());
                    return;
                }
                mes = it->second;
            }
            mes->remove(msg_id);
        }

        size_t getable_count(const std::string &qname)
        {
            QueueMessage::ptr mes;
            {
                std::lock_guard<std::mutex> lock(_mutex);
                auto it = _queue_mes.find(qname);
                if (it == _queue_mes.end())
                {
                    ELOG("没有找到队列:%s", qname.c_str());
                    return;
                }
                mes = it->second;
            }

            return mes->getable();
        }
        size_t total_count(const std::string &qname)
        {
            QueueMessage::ptr mes;
            {
                std::lock_guard<std::mutex> lock(_mutex);
                auto it = _queue_mes.find(qname);
                if (it == _queue_mes.end())
                {
                    ELOG("没有找到队列:%s", qname.c_str());
                    return;
                }
                mes = it->second;
            }

            return mes->total_count();
        }
        size_t durable_count(const std::string &qname)
        {
            QueueMessage::ptr mes;
            {
                std::lock_guard<std::mutex> lock(_mutex);
                auto it = _queue_mes.find(qname);
                if (it == _queue_mes.end())
                {
                    ELOG("没有找到队列:%s", qname.c_str());
                    return;
                }
                mes = it->second;
            }

            return mes->durable_count();
        }
        size_t waitack_count(const std::string &qname)
        {
            QueueMessage::ptr mes;
            {
                std::lock_guard<std::mutex> lock(_mutex);
                auto it = _queue_mes.find(qname);
                if (it == _queue_mes.end())
                {
                    ELOG("没有找到队列:%s", qname.c_str());
                    return;
                }
                mes = it->second;
            }

            return mes->waitack_count();
        }

    private:
        std::mutex _mutex;
        std::string _basdir;
        std::unordered_map<std::string, QueueMessage::ptr> _queue_mes;
    };
}
#endif
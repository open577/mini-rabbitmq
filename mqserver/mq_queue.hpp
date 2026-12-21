#pragma once
#include "../mqcommon/mes.pb.h"
#include "../mqcommon/mq_split.h"
#include "../mqcommon/mq_mylog.h"

#include <string>
#include <unordered_map>
#include <memory>

namespace mymq
{
    class MsgQueue
    {
    private:
        std::string _name;
        bool _durable;
        bool _exclusive; // 是否独占
        bool _auto_delete;
        std::unordered_map<std::string, std::string> _args;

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
}
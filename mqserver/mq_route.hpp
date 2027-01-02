#ifndef _MQ_ROUTE_
#define _MQ_ROUTE_
#include "../mqcommon/mq_split.h"

#include <string>
#include <vector>

namespace mymq {
class Route {
  public:
    static bool Routing(const std::string &routinekey) {
        // a-z A-Z 0-9 .

        for (auto ch : routinekey) {
            if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9'))
                continue;
            else
                return false;
        }
        return true;
    }

    static bool Bingding(const std::string &bindingkey) {
        // a-z A-Z 0-9 .

        for (auto ch : bindingkey) {
            if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9')||(ch=='.'||ch=='*')||(ch=='#'||ch=='_'))
                continue;
            else
                return false;
        }
        // * # , # * , # #
        std::vector<std::string> table;
        Split::split(bindingkey, ".", table);
        for (int i = 1; i < table.size(); i++) {
            if (table[i] == "#" && table[i - 1] == "*")
                return false;
            else if (table[i] == "*" && table[i - 1] == "#")
                return false;
            else if (table[i] == "#" && table[i - 1] == "#")
                return false;
        }
        return true;
    }
};
} // namespace mymq
#endif

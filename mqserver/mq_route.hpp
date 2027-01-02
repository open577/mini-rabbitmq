#ifndef _MQ_ROUTE_
#define _MQ_ROUTE_
#include "../mqcommon/mes.pb.h"
#include "../mqcommon/mq_split.h"

#include <string>
#include <vector>

namespace mymq {
class Route {
  public:
    static bool Routing(const std::string &routinekey) {
        // a-z A-Z 0-9 .

        for (auto ch : routinekey) {
            if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') ||
                (ch == '_' || ch == '.'))
                continue;
            else
                return false;
        }
        return true;
    }

    static bool Bingding(const std::string &bindingkey) {
        // a-z A-Z 0-9 .

        for (auto ch : bindingkey) {
            if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') ||
                (ch == '.' || ch == '*') || (ch == '#' || ch == '_'))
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

    static bool route(ExchangeType type, const std::string &routekey, std::string &bindkey) {
        if (type == ExchangeType::DIRECT)
            return routekey == bindkey;
        else if (type == ExchangeType::FANOUT)
            return true;
        std::vector<std::string> b_key, r_key;
        Split::split(routekey, ".", r_key);
        Split::split(bindkey, ".", b_key);
        std::vector<std::vector<bool>> dp(b_key.size() + 1, std::vector<bool>(r_key.size() + 1, false));
        dp[0][0] = true;
        
        for (int i = 1; i <= (int)b_key.size(); i++)
            if (b_key[i - 1] == "#")
                dp[i][0] = dp[i - 1][0];

        for (int i = 1; i <= (int)b_key.size(); i++) {
            for (int j = 1; j <= (int)r_key.size(); j++) {
                if (b_key[i - 1] == r_key[j - 1] || b_key[i - 1] == "*")
                    dp[i][j] = dp[i - 1][j - 1];
                else if (b_key[i - 1] == "#")
                    dp[i][j] = dp[i - 1][j - 1] || dp[i][j - 1] || dp[i - 1][j];
            }
        }
        return dp[b_key.size()][r_key.size()];
    }
};
} // namespace mymq
#endif

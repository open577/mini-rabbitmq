#ifndef _M_SPL_
#define _M_SPL_
#include <iostream>
#include <vector>
#include <string>

namespace mymq
{
    class Split
    {
        public:
        static size_t split(const std::string &str, const std::string &step, std::vector<std::string> &result)
        {
            size_t fast = 0, slow = 0;
            while (slow < str.size())
            {
                fast = str.find(step, slow);
                if (fast == std::string::npos)
                {
                    result.push_back(str.substr(slow));
                    return result.size();
                }

                if (fast == slow)
                {
                    slow = fast + step.size();
                    continue;
                }

                result.push_back(str.substr(slow, fast - slow));
                slow = fast + step.size();
            }

            return result.size();
        }
    };
}

#endif
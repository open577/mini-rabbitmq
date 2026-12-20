#ifndef _M_UUID_
#define _M_UUID_

#include <iostream>
#include <sstream>
#include <atomic>
#include <iomanip>
#include <random>

namespace mymq
{
    class Uuid
    {
    public:
        static std::string uuid()
        {
            std::random_device rd;                                   // 用于从操作系统获取 硬件真随机数
            int num = rd();                                          // 调用 rd() 取一个随机数
            std::mt19937_64 md(num);                                 // 用种子 num 初始化一个 mt19937_64 伪随机数引擎 md；之后 md() 就能反复生成 64 位伪随机数。
            std::uniform_int_distribution<int> distribution(0, 255); // 限定以后生成的整数范围为 0～255
            std::stringstream ss;
            for (int i = 0; i < 8; i++)
            {
                ss << std::setw(2) << std::setfill('0') << std::hex << distribution(md);
                if (i == 3 || i == 5 || i == 7)
                    ss << '-';
            }

            static std::atomic<int> count(1);
            size_t sql = count.fetch_add(1);
            for (int i = 7; i >= 0; i--)
            {
                ss << std::setw(2) << std::setfill('0') << std::hex << ((sql >> 8 * i) & 0xff);
            }
            return ss.str();
        }
    };
}
#endif
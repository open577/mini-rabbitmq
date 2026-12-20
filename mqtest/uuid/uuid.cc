#include <iostream>
#include <sstream>
#include <atomic>
#include <iomanip>
#include <random>

std::string uuid()
{
    std::random_device rd;
    int num = rd();
    std::mt19937_64 md(num);
    std::uniform_int_distribution<int> distribution(0, 255);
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
        ss << std::setw(2) << std::setfill('0') << std::hex << ((sql >> 8*i) & 0xff);
    }
    return ss.str();
}

int main()
{
    for(int i=0;i<20;i++)
    {
        std::cout<<uuid()<<std::endl;
    }
    return 0;
}
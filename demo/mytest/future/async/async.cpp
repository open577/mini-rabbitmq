#include <iostream>
#include <future>
#include <chrono>
#include <thread>

int ADD(int num1, int num2)
{
    std::cout << "加法" << std::endl;
    return num1 + num2;
}

int main()
{
    int a=11,b=22;
    std::cout << "--------1----------\n";
    std::future<int> result = std::async(std::launch::deferred, ADD, 11, 22);
    std::this_thread::sleep_for(std::chrono::seconds(1));
    std::cout << "--------2----------\n";
    int sum = result.get();
    std::cout << "--------3----------\n";
    std::cout << sum << std::endl;
    return 0;
}
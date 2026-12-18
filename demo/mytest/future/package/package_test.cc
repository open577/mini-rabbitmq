#include <iostream>
#include <future>
#include <chrono>
#include <thread>
#include <unistd.h>
#include <memory>

int ADD(int num1, int num2)
{
    sleep(2);
    std::cout << "加法" << std::endl;
    return num1 + num2;
}

int main()
{
    // std::packaged_task<int(int,int)> task(ADD);
    // std::future<int> fu=task.get_future();

    // task(10,20);
    // std::cout<<fu.get()<<std::endl;

    std::shared_ptr<std::packaged_task<int(int, int)>> task = std::make_shared<std::packaged_task<int(int, int)>>(ADD);
    std::future<int> fu = task->get_future();

    std::thread thr([task]() {
        (*task)(10,20);
    });

    int count=5;
    while(count--)
    {
        sleep(1);
        std::cout<<count<<std::endl;
    }
    std::cout<<fu.get()<<std::endl;
    thr.join();

    return 0;
}
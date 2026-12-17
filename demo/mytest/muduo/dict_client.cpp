#include "../include/muduo/net/TcpClient.h"
#include "../include/muduo/net/EventLoop.h"
#include "../include/muduo/net/TcpConnection.h"
#include "../include/muduo/net/EventLoopThread.h"
#include "../include/muduo/base/CountDownLatch.h"
#include <iostream>
#include <string>
#include <functional>

class DictClient
{
public:
    DictClient(const std::string &sip, const int &sport)
        : _loop(), _client(_loop.startLoop(), muduo::net::InetAddress(sip, sport), "client"), _latch(1)
    {
        _client.setConnectionCallback(std::bind(&DictClient::OnConnection, this, std::placeholders::_1));
        _client.setMessageCallback(std::bind(&DictClient::OnMessage, this,
                                             std::placeholders::_1,
                                             std::placeholders::_2,
                                             std::placeholders::_3));
    }
    void connect()
    {
        _client.connect();
        _latch.wait();
    }
    // bool send(const std::string &mes)
    // {
    //     std::cout<<"send"<<std::endl;
    //     if (_connection->connected())
    //     {
    //         _connection->send(mes);
    //         return true;
    //     }
    //     return false;
    // }

    bool send(const std::string &mes)
    {
        auto conn = _connection; // 拷贝一份，避免竞态
        if (conn && conn->connected())
        {
            conn->send(mes);
            return true;
        }
        return false;
    }
    void OnConnection(const muduo::net::TcpConnectionPtr &conn)
    {
        if (conn->connected())
        {
            _connection = conn;
            _latch.countDown();
        }
        else
            _connection.reset();
        _latch.countDown();
        std::cout << conn.get() << "CONNECTION" << (conn->connected() ? "UP" : "DOWN");
    }
    void OnMessage(const muduo::net::TcpConnectionPtr &conn,
                   muduo::net::Buffer *buf,
                   muduo::Timestamp t)
    {
        std::cout << buf->retrieveAllAsString() << std::endl;
    }

private:
    muduo::net::EventLoopThread _loop;
    muduo::net::TcpClient _client;
    muduo::net::TcpConnectionPtr _connection;
    muduo::CountDownLatch _latch;
};

int main()
{
    DictClient diec("127.0.0.1", 8085);
    diec.connect();
    std::string mes;
    std::cout << "请输入" << std::endl;
    std::getline(std::cin, mes);
    std::cin >> mes;
    diec.send(mes);
    return 0;
}
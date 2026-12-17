#include "../include/muduo/net/TcpServer.h"
#include "../include/muduo/net/EventLoop.h"
#include "../include/muduo/net/TcpConnection.h"
#include <iostream>
#include <functional>
#include <string>
#include <unordered_map>

class DictServer
{
public:
    DictServer(uint32_t port) : _tcpserver(&_enevtloop, muduo::net::InetAddress("0.0.0.0",port), "Name", muduo::net::TcpServer::kNoReusePort)
    {
        _tcpserver.setConnectionCallback(std::bind(&DictServer::OnConnection, this, std::placeholders::_1));

        _tcpserver.setMessageCallback(std::bind(&DictServer::OnMessage, this,
                                                std::placeholders::_1,
                                                std::placeholders::_2,
                                                std::placeholders::_3));
    }

    void OnConnection(const muduo::net::TcpConnectionPtr &conn)
    {
        std::cout << conn.get() << "CONNECTION" << (conn->connected() ? "UP" : "DOWN");
    }

    std::string Deletstep(const std::string &mes)
    {
        int pos = mes.find("\r\n");
        std::string res = mes.substr(0, pos);
        return res;
    }

    void trim_end(std::string &s)
    {
        while (!s.empty() && (s.back() == '\n' || s.back() == '\r'))
        {
            s.pop_back();
        }
    }
    std::string translate(std::string &mes)
    {
        std::unordered_map<std::string, std::string> dic =
            {
                {"你好", "hello"},
                {"apple", "苹果"},
                {"world", "世界"}};
        // trim_end(mes);
        // auto pos = dic.find(mes);

        std::string res = Deletstep(mes);
        auto pos = dic.find(res);
        if (pos != dic.end())
        {
            return pos->second;
        }
        return "没有找到";
    }
    void OnMessage(const muduo::net::TcpConnectionPtr &conn,
                   muduo::net::Buffer *buf,
                   muduo::Timestamp t)
    {
        std::string msg = buf->retrieveAllAsString();
        if (msg.back() == '\n')
            msg.pop_back();
        std::string rsp = translate(msg);
        conn->send(rsp);
    }

    void Start()
    {
        _tcpserver.start();
        _enevtloop.loop();
    }
    ~DictServer() {}

private:
    muduo::net::EventLoop _enevtloop;
    muduo::net::TcpServer _tcpserver;
};

int main()
{
    DictServer dict(8085);
    dict.Start();
    return 0;
}
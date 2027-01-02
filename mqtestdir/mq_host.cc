#include "../mqserver/mq_host.hpp"
#include <google/protobuf/map.h>
#include <gtest/gtest.h>

// google::protobuf::Map<std::string,std::string>

// map=google::protobuf::Map<std::string,std::string>();
std::unordered_map<std::string, std::string> map = std::unordered_map<std::string, std::string>();
mymq::VirtualHost::ptr _host;
class HostTest : public testing::Test {
  public:
    virtual void SetUp() override {
        _host = std::make_shared<mymq::VirtualHost>("host1", "./data/host1/message/", "./data/host1/host1.db");
        _host->declarExchange("exchange1", mymq::ExchangeType::DIRECT, true, false, map);
        _host->declarExchange("exchange2", mymq::ExchangeType::DIRECT, true, false, map);
        _host->declarExchange("exchange3", mymq::ExchangeType::DIRECT, true, false, map);

        _host->declarQueue("queue1", true, false, false, map);
        _host->declarQueue("queue2", true, false, false, map);
        _host->declarQueue("queue3", true, false, false, map);

        _host->bind("exchange1", "queue1", "news.music.#");
        _host->bind("exchange1", "queue2", "news.music.#");
        _host->bind("exchange1", "queue3", "news.music.#");

        _host->bind("exchange2", "queue1", "news.music.#");
        _host->bind("exchange2", "queue2", "news.music.#");
        _host->bind("exchange2", "queue3", "news.music.#");

        _host->bind("exchange3", "queue1", "news.music.#");
        _host->bind("exchange3", "queue2", "news.music.#");
        _host->bind("exchange3", "queue3", "news.music.#");

        _host->basicPublish("queue1", nullptr, "Hello World-1", mymq::DeliveryMode::DURABLE);
        _host->basicPublish("queue1", nullptr, "Hello World-2", mymq::DeliveryMode::DURABLE);
        _host->basicPublish("queue1", nullptr, "Hello World-3", mymq::DeliveryMode::DURABLE);

        _host->basicPublish("queue2", nullptr, "Hello World-1", mymq::DeliveryMode::DURABLE);
        _host->basicPublish("queue2", nullptr, "Hello World-2", mymq::DeliveryMode::DURABLE);
        _host->basicPublish("queue2", nullptr, "Hello World-3", mymq::DeliveryMode::DURABLE);

        _host->basicPublish("queue3", nullptr, "Hello World-1", mymq::DeliveryMode::DURABLE);
        _host->basicPublish("queue3", nullptr, "Hello World-2", mymq::DeliveryMode::DURABLE);
        _host->basicPublish("queue3", nullptr, "Hello World-3", mymq::DeliveryMode::DURABLE);
    }
    virtual void TearDown() override { _host->clear(); }

  public:
    mymq::VirtualHost::ptr _host;
};
TEST_F(HostTest, init_test) {
    ASSERT_EQ(_host->existsExchange("exchange1"), true);
    ASSERT_EQ(_host->existsExchange("exchange2"), true);
    ASSERT_EQ(_host->existsExchange("exchange3"), true);

    ASSERT_EQ(_host->existsQueue("queue1"), true);
    ASSERT_EQ(_host->existsQueue("queue2"), true);
    ASSERT_EQ(_host->existsQueue("queue3"), true);

    ASSERT_EQ(_host->existsBinding("exchange1", "queue1"), true);
    ASSERT_EQ(_host->existsBinding("exchange1", "queue2"), true);
    ASSERT_EQ(_host->existsBinding("exchange1", "queue3"), true);

    ASSERT_EQ(_host->existsBinding("exchange2", "queue1"), true);
    ASSERT_EQ(_host->existsBinding("exchange2", "queue2"), true);
    ASSERT_EQ(_host->existsBinding("exchange2", "queue3"), true);

    ASSERT_EQ(_host->existsBinding("exchange3", "queue1"), true);
    ASSERT_EQ(_host->existsBinding("exchange3", "queue2"), true);
    ASSERT_EQ(_host->existsBinding("exchange3", "queue3"), true);

    mymq::Messageptr msg1 = _host->basicConsume("queue1");
    ASSERT_EQ(msg1->payload().body(), std::string("Hello World-1"));
    mymq::Messageptr msg2 = _host->basicConsume("queue1");
    ASSERT_EQ(msg2->payload().body(), std::string("Hello World-2"));
    mymq::Messageptr msg3 = _host->basicConsume("queue1");
    ASSERT_EQ(msg3->payload().body(), std::string("Hello World-3"));
    mymq::Messageptr msg4 = _host->basicConsume("queue1");
    ASSERT_EQ(msg4.get(), nullptr);
}

TEST_F(HostTest, remove_exchange) {
    _host->deleteExchange("exchange1");
    ASSERT_EQ(_host->existsBinding("exchange1", "queue1"), false);
    ASSERT_EQ(_host->existsBinding("exchange1", "queue2"), false);
    ASSERT_EQ(_host->existsBinding("exchange1", "queue3"), false);
}

TEST_F(HostTest, remove_queue) {
    _host->deleteQueue("queue1");
    ASSERT_EQ(_host->existsBinding("exchange1", "queue1"), false);
    ASSERT_EQ(_host->existsBinding("exchange2", "queue1"), false);
    ASSERT_EQ(_host->existsBinding("exchange3", "queue1"), false);

    mymq::Messageptr msg1 = _host->basicConsume("queue1");
    ASSERT_EQ(msg1.get(), nullptr);
}

TEST_F(HostTest, ack_message) {
    mymq::Messageptr msg1 = _host->basicConsume("queue1");
    ASSERT_EQ(msg1->payload().body(), std::string("Hello World-1"));
    _host->basicAck(std::string("queue1"),
    msg1->payload().properties().id());

    mymq::Messageptr msg2 = _host->basicConsume("queue1");
    ASSERT_EQ(msg2->payload().body(), std::string("Hello World-2"));
    _host->basicAck(std::string("queue1"),
    msg2->payload().properties().id());

    mymq::Messageptr msg3 = _host->basicConsume("queue1");
    ASSERT_EQ(msg3->payload().body(), std::string("Hello World-3"));
    _host->basicAck(std::string("queue1"),
    msg3->payload().properties().id());

}

int main(int argc, char *argv[]) {
    testing::InitGoogleTest(&argc, argv);
    //   testing::AddGlobalTestEnvironment(new HostTest);
    return RUN_ALL_TESTS();
}

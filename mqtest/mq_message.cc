#include "../mqserver/mq_message.hpp"
#include <cstddef>
#include <gtest/gtest.h>

mymq::MessageManager::ptr mmp;

class MessageTest : public testing::Environment {
public:
  virtual void SetUp() override {
    mmp = std::make_shared<mymq::MessageManager>("./data/message/");
  }

//   virtual void TearDown() override { mmp->clear(); }
};

// TEST(gtest,mesmanager)
// {
//     mmp->initQueueMessage(("queue1"));
//     mmp->insert("queue1",nullptr,"hello word1",true);
//     mmp->insert("queue1",nullptr,"hello word2",true);
//     mmp->insert("queue1",nullptr,"hello word3",true);
//     ASSERT_EQ((mmp->total_count("queue1")), 3);
// }

// TEST(gtest,deletemessage)
// {
//     msm->destroyQueueMessage("queue1");
//     ASSERT_EQ((msm->total_count("queue1")), 0);

// }

// TEST(message_test, insert_test) {
//   mmp->initQueueMessage(("queue1"));

//   mymq::BasicProperties properties;
//   properties.set_id(mymq::Uuid::uuid());
//   properties.set_delivery_mode(mymq::DeliveryMode::DURABLE);
//   properties.set_routing_key("news.music.pop");
//   mmp->insert("queue1", &properties, "Hello World-1",mymq::DeliveryMode::DURABLE);
//   mmp->insert("queue1", nullptr, "Hello World-2", mymq::DeliveryMode::DURABLE);
//   mmp->insert("queue1", nullptr, "Hello World-3", mymq::DeliveryMode::DURABLE);
//   mmp->insert("queue1", nullptr, "Hello World-4", mymq::DeliveryMode::DURABLE);
//   mmp->insert("queue1", nullptr, "Hello World-5",mymq::DeliveryMode::UNDURABLE);

//   ASSERT_EQ(mmp->getable_count("queue1"), 5);
//   ASSERT_EQ(mmp->total_count("queue1"), 4);
//   ASSERT_EQ(mmp->durable_count("queue1"), 4);
//   ASSERT_EQ(mmp->waitack_count("queue1"), 0);
// }

// TEST(message_test, select_test) {
//     ASSERT_EQ(mmp->getable_count("queue1"), 5);
//     mymq::Messageptr msg1 = mmp->front("queue1");
//     ASSERT_NE(msg1.get(), nullptr);
//     ASSERT_EQ(msg1->payload().body(), std::string("Hello World-1"));
//     ASSERT_EQ(mmp->getable_count("queue1"), 4);
//     ASSERT_EQ(mmp->waitack_count("queue1"), 1);

//     mymq::Messageptr msg2 = mmp->front("queue1");
//     ASSERT_NE(msg2.get(), nullptr);
//     ASSERT_EQ(msg2->payload().body(), std::string("Hello World-2"));
//     ASSERT_EQ(mmp->getable_count("queue1"), 3);
//     ASSERT_EQ(mmp->waitack_count("queue1"), 2);

//     mymq::Messageptr msg3 = mmp->front("queue1");
//     ASSERT_NE(msg3.get(), nullptr);
//     ASSERT_EQ(msg3->payload().body(), std::string("Hello World-3"));
//     ASSERT_EQ(mmp->getable_count("queue1"), 2);
//     ASSERT_EQ(mmp->waitack_count("queue1"), 3);

//     mymq::Messageptr msg4 = mmp->front("queue1");
//     ASSERT_NE(msg4.get(), nullptr);
//     ASSERT_EQ(msg4->payload().body(), std::string("Hello World-4"));
//     ASSERT_EQ(mmp->getable_count("queue1"), 1);
//     ASSERT_EQ(mmp->waitack_count("queue1"), 4);

//     mymq::Messageptr msg5 = mmp->front("queue1");
//     ASSERT_NE(msg5.get(), nullptr);
//     ASSERT_EQ(msg5->payload().body(), std::string("Hello World-5"));
//     ASSERT_EQ(mmp->getable_count("queue1"), 0);
//     ASSERT_EQ(mmp->waitack_count("queue1"), 5);
// }
//删除消息测试：确认一条消息，查看持久化消息数量，待确认消息数量
// TEST(message_test, delete_test) {
//     ASSERT_EQ(mmp->getable_count("queue1"), 5);
//     mymq::Messageptr msg1 = mmp->front("queue1");
//     ASSERT_NE(msg1.get(), nullptr);
//     ASSERT_EQ(msg1->payload().body(), std::string("Hello World-1"));
//     ASSERT_EQ(mmp->getable_count("queue1"), 4);
//     ASSERT_EQ(mmp->waitack_count("queue1"), 1);
//     mmp->ack("queue1", msg1->payload().properties().id());
//     ASSERT_EQ(mmp->waitack_count("queue1"), 0);
//     ASSERT_EQ(mmp->durable_count("queue1"), 3);
//     ASSERT_EQ(mmp->total_count("queue1"), 4);
// }

//恢复历史数据测试

mymq::MessageManager::ptr mmp1;
class MessageTest2 : public testing::Environment {
    public:
        virtual void SetUp() override {
            mmp1 = std::make_shared<mymq::MessageManager>("./data/message/");
        }
        virtual void TearDown() override {
            //mmp->clear();
        }
};
TEST(message_test2, recovery_test) {
    mmp1->initQueueMessage("queue1");
    ASSERT_EQ(mmp1->getable_count("queue1"), 4);
    mymq::Messageptr msg1 = mmp1->front("queue1");
    ASSERT_NE(msg1.get(), nullptr);
    ASSERT_EQ(msg1->payload().body(), std::string("Hello World-1"));
    ASSERT_EQ(mmp1->getable_count("queue1"), 3);
    ASSERT_EQ(mmp1->waitack_count("queue1"), 1);

    // mymq::Messageptr msg2 = mmp1->front("queue1");
    // ASSERT_NE(msg2.get(), nullptr);
    // ASSERT_EQ(msg2->payload().body(), std::string("Hello World-2"));
    // ASSERT_EQ(mmp1->getable_count("queue1"), 2);
    // ASSERT_EQ(mmp1->waitack_count("queue1"), 2);

    // mymq::Messageptr msg3 = mmp1->front("queue1");
    // ASSERT_NE(msg3.get(), nullptr);
    // ASSERT_EQ(msg3->payload().body(), std::string("Hello World-3"));
    // ASSERT_EQ(mmp1->getable_count("queue1"), 1);
    // ASSERT_EQ(mmp1->waitack_count("queue1"), 3);

    // mymq::Messageptr msg4 = mmp1->front("queue1");
    // ASSERT_NE(msg4.get(), nullptr);
    // ASSERT_EQ(msg4->payload().body(), std::string("Hello World-4"));
    // ASSERT_EQ(mmp1->getable_count("queue1"), 0);
    // ASSERT_EQ(mmp1->waitack_count("queue1"), 4);
}
int main(int argc, char *argv[]) {
  testing::InitGoogleTest(&argc, argv);
  testing::AddGlobalTestEnvironment(new MessageTest2);
  return RUN_ALL_TESTS();
}
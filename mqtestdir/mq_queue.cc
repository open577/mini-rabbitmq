#include "../mqserver/mq_queue.hpp"
#include "gtest/gtest.h"
#include <iostream>

mymq::MsgQueueManager::ptr mqmp;

class QueueTest : public testing::Environment
{
public:
    virtual void SetUp() override
    {
        mqmp = std::make_shared<mymq::MsgQueueManager>("./data/meta.db");
    }
    virtual void TearDown() override
    {
        mqmp->clear();
    }
};

TEST(queue_test, insert_test)
{
    std::unordered_map<std::string, std::string> map = {{"k1", "v1"}};
    mqmp->declearQueue("queue1", true, false, false, map);
    mqmp->declearQueue("queue2", true, false, false, map);
    mqmp->declearQueue("queue3", true, false, false, map);
    mqmp->declearQueue("queue4", true, false, false, map);
    ASSERT_EQ(mqmp->size(), 4);
}

TEST(queue_test, select_test)
{
    // mqmp->clear();
    mqmp->deleteQueue("queue3");
    ASSERT_EQ(mqmp->exists("queue1"), true);
    ASSERT_EQ(mqmp->exists("queue2"), true);
    ASSERT_EQ(mqmp->exists("queue3"), false);
    ASSERT_EQ(mqmp->exists("queue4"), true);

    mymq::MsgQueue::ptr mqp = mqmp->selectQueue("queue3");
    ASSERT_EQ(mqp, nullptr);

    mymq::QueueMap qmap = mqmp->allQueues();
    for (auto &it : qmap)
    {
        std::cout << it.first << " " << it.second << std::endl;
    }
    // ASSERT_EQ(mqp->_name, "queue3");
    // ASSERT_EQ(mqp->_durable, true);
    // ASSERT_EQ(mqp->_exclusive, false);
    // ASSERT_EQ(mqp->_auto_delete, false);
    // ASSERT_EQ(mqp->getArgs(), std::string("k1=v1&"));
}

// TEST(queue_test, remove_test) {
//     mqmp->deleteQueue("queue3");
//     ASSERT_EQ(mqmp->exists("queue3"), false);
// }

int main(int argc, char *argv[])
{
    testing::InitGoogleTest(&argc, argv);
    testing::AddGlobalTestEnvironment(new QueueTest);

    return RUN_ALL_TESTS();
}
#include "../mqserver/mq_bind.hpp"
#include "../mqcommon/mq_uuid.h"
#include <gtest/gtest.h>

mymq::BindingManager::ptr bmp;

class QueueTest : public testing::Environment
{
public:
    virtual void SetUp() override
    {
        bmp = std::make_shared<mymq::BindingManager>("./data/meta.db");
    }
    virtual void TearDown() override
    {
        // bmp->clear();
    }
};


TEST(queue_test, insert_test) {
    bmp->bind("exchange1", "queue1", "news.music.#", true);
    bmp->bind("exchange1", "queue2", "news.sport.#", true);
    bmp->bind("exchange1", "queue3", "news.gossip.#", true);
    bmp->bind("exchange2", "queue1", "news.music.pop", true);
    bmp->bind("exchange2", "queue2", "news.sport.football", true);
    bmp->bind("exchange2", "queue3", "news.gossip.#", true);
    ASSERT_EQ(bmp->size(), 6);
}
TEST(gtest,bind)
{
    // bool a=bmp->bind("exchange1","queue1",mymq::Uuid::uuid(),true);
    // ASSERT_EQ(a,true);
    // a=bmp->bind("exchange1","queue2",mymq::Uuid::uuid(),true);
    // ASSERT_EQ(a,true);
    // a=bmp->bind("exchange1","queue3",mymq::Uuid::uuid(),true);
    // ASSERT_EQ(a,true);
    // ASSERT_EQ(bmp->size(),3);
    // std::cout<<bmp->size()<<std::endl;
    ASSERT_EQ(bmp->exists("exchange1","queue1"),true);
    bmp->unBind("exchange1","queue1");
    ASSERT_EQ(bmp->size(),5);
    ASSERT_EQ(bmp->exists("exchange1","queue1"),false);

    mymq::Binding::ptr mp=bmp->getBinding("exchange1","queue2");
    ASSERT_NE(mp,nullptr);


    mymq::MsgQueueBindingMap exmap=bmp->getExchangeBindings("exchange1");
    for(auto &it:exmap)
    {
        std::cout<<it.first<<" "<<it.second<<std::endl;
    }

    bmp->removeExchangeBindings("exchange1");
    ASSERT_EQ(bmp->size(),3);

    bmp->removeMsgBingings("queue2");
    ASSERT_EQ(bmp->size(),2);
}

int main(int argc,char *argv[])
{
    testing::InitGoogleTest(&argc,argv);
    testing::AddGlobalTestEnvironment(new QueueTest);
    return  RUN_ALL_TESTS();
}
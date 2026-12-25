#include "../mqserver/mq_exchange.hpp"
#include <iostream>
#include <gtest/gtest.h>


mymq::ExchangeManager::ptr emp;
mymq::Exchange::ptr ex;

class ExchangeTest : public testing::Environment {
public:
    virtual void SetUp() override {
        emp = std::make_shared<mymq::ExchangeManager>("./data/meta.db");
    }

    virtual void TearDown() override {
        emp->clear();
    }
};

TEST(gtest,exchange_test)
{
    // std::unordered_map<std::string, std::string> map;
    google::protobuf::Map<std::string, std::string> map;
    emp->declearExchange("exchange1", mymq::ExchangeType::DIRECT, true, false, map);
    emp->declearExchange("exchange2", mymq::ExchangeType::DIRECT, true, false, map);
    emp->declearExchange("exchange3", mymq::ExchangeType::DIRECT, true, false, map);
    emp->declearExchange("exchange4", mymq::ExchangeType::DIRECT, true, false, map);
    std::cout<<emp->size()<<std::endl;
    ASSERT_EQ(emp->size(), 4);
    ASSERT_TRUE(emp->deleteExchange("exchange1"));
    ASSERT_EQ(emp->size(), 3);
    ASSERT_FALSE(emp->getexchaneg("exchange1"));
    emp->clear();
    ASSERT_EQ(emp->size(), 0);

    
}

int main(int argc,char* argv[])
{
    testing::InitGoogleTest(&argc, argv);
    testing::AddGlobalTestEnvironment(new ExchangeTest);
    return RUN_ALL_TESTS();
}
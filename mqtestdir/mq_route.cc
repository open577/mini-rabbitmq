#include "../mqserver/mq_route.hpp"
#include <gtest/gtest.h>

class QueueTest : public testing::Environment {
    public:
        virtual void SetUp() override {
        }
        virtual void TearDown() override {
            //bmp->clear();
        }
};

// TEST(route_test, legal_routing_key) {
//     std::string rkey1 = "news.music.pop";
//     std::string rkey2 = "news..music.pop";
//     std::string rkey3 = "news.,music.pop";
//     std::string rkey4 = "news.music_123.pop";
//     ASSERT_EQ(mymq::Route::Routing(rkey1), true);
//     ASSERT_EQ(mymq::Route::Routing(rkey2), true);
//     ASSERT_EQ(mymq::Route::Routing(rkey3), false);
//     ASSERT_EQ(mymq::Route::Routing(rkey4), true);
// }
// TEST(route_test, legal_binding_key) {
//     std::string bkey1 = "news.music.pop";
//     std::string bkey2 = "news.#.music.pop";
//     std::string bkey3 = "news.#.*.music.pop";//
//     std::string bkey4 = "news.*.#.music.pop";//
//     std::string bkey5 = "news.#.#.music.pop";//
//     std::string bkey6 = "news.*.*.music.pop";
//     std::string bkey7 = "news.,music_123.pop";//
//     ASSERT_EQ(mymq::Route::Bingding(bkey1), true);
//     ASSERT_EQ(mymq::Route::Bingding(bkey2), true);
//     ASSERT_EQ(mymq::Route::Bingding(bkey3), false);
//     ASSERT_EQ(mymq::Route::Bingding(bkey4), false);
//     ASSERT_EQ(mymq::Route::Bingding(bkey5), false);
//     ASSERT_EQ(mymq::Route::Bingding(bkey6), true);
//     ASSERT_EQ(mymq::Route::Bingding(bkey7), false);
// }
TEST(route_test, route) {
    std::vector<std::string> bkeys = {
        "aaa",
        "aaa.bbb",
        "aaa.bbb", 
        "aaa.bbb",
        "aaa.#.bbb",
        "aaa.bbb.#",
        "#.bbb.ccc",
        "aaa.bbb.ccc",
        "aaa.*",
        "aaa.*.bbb",
        "*.aaa.bbb", 
        "#",   
        "aaa.#", 
        "aaa.#",  
        "aaa.#.ccc",
        "aaa.#.ccc",
        "aaa.#.ccc",
        "#.ccc",
        "#.ccc",
        "aaa.#.ccc.ccc",
        "aaa.#.bbb.*.bbb"
    };
    std::vector<std::string> rkeys = {
        "aaa",
        "aaa.bbb",    
        "aaa.bbb.ccc",        
        "aaa.ccc",        
        "aaa.bbb.ccc",        
        "aaa.ccc.bbb",        
        "aaa.bbb.ccc.ddd",    
        "aaa.bbb.ccc",       
        "aaa.bbb",         
        "aaa.bbb.ccc",      
        "aaa.bbb",         
        "aaa.bbb.ccc",       
        "aaa.bbb",        
        "aaa.bbb.ccc",     
        "aaa.ccc",        
        "aaa.bbb.ccc",       
        "aaa.aaa.bbb.ccc",  
        "ccc",         
        "aaa.bbb.ccc",    
        "aaa.bbb.ccc.ccc.ccc",
        "aaa.ddd.ccc.bbb.eee.bbb"
    };
    std::vector<bool> result = {
        true,
        true,
        false,
        false,
        false,
        false,
        false,
        true,
        true,
        false,
        false,
        true,
        true,
        true,
        true,
        true,
        true,
        true,
        true,
        true,
        true
    };

    std::cout<<mymq::Route::route(mymq::ExchangeType::TOPIC, rkeys[0], bkeys[0])<<std::endl;
    for (int i = 0; i < bkeys.size(); i++) {
        ASSERT_EQ(mymq::Route::route(mymq::ExchangeType::TOPIC, rkeys[i], bkeys[i]), result[i]);
    }
}

int main(int argc,char *argv[])
{
    testing::InitGoogleTest(&argc, argv);
    testing::AddGlobalTestEnvironment(new QueueTest);
    return RUN_ALL_TESTS();
}
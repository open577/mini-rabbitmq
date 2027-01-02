all:exchangetest queuetest bindtest messagetest hosttest routetest
exchangetest:mq_exchange.cc ../mqcommon/mes.pb.cc
	g++ -o $@ $^ -std=c++11 -lsqlite3 -lprotobuf -lgtest -lpthread -lgtest_main
queuetest:mq_queue.cc ../mqcommon/mes.pb.cc
	g++ -o $@ $^ -std=c++11 -lsqlite3 -lprotobuf -lgtest -lpthread -lgtest_main
bindtest:mq_bind.cc ../mqcommon/mes.pb.cc
	g++ -o $@ $^ -std=c++11 -lsqlite3 -lprotobuf -lgtest -lpthread -lgtest_main
messagetest:mq_message.cc ../mqcommon/mes.pb.cc
	g++ -o $@ $^ -std=c++11 -lsqlite3 -lprotobuf -lgtest -lpthread -lgtest_main
hosttest:mq_host.cc ../mqcommon/mes.pb.cc
	g++ -o $@ $^ -std=c++11 -lsqlite3 -lprotobuf -lgtest -lpthread -lgtest_main
routetest:mq_route.cc ../mqcommon/mes.pb.cc
	g++ -o $@ $^ -std=c++11 -lsqlite3 -lprotobuf -lgtest -lpthread -lgtest_main
clean:
	exchangetest queuetest bindtest messagetest hosttest routetest
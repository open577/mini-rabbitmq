all:exchange queue bind message host
exchange:mq_exchange.cc ../mqcommon/mes.pb.cc
	g++ -o $@ $^ -std=c++11 -lsqlite3 -lprotobuf -lgtest -lpthread -lgtest_main
queue:mq_queue.cc ../mqcommon/mes.pb.cc
	g++ -o $@ $^ -std=c++11 -lsqlite3 -lprotobuf -lgtest -lpthread -lgtest_main
bind:mq_bind.cc ../mqcommon/mes.pb.cc
	g++ -o $@ $^ -std=c++11 -lsqlite3 -lprotobuf -lgtest -lpthread -lgtest_main
message:mq_message.cc ../mqcommon/mes.pb.cc
	g++ -o $@ $^ -std=c++11 -lsqlite3 -lprotobuf -lgtest -lpthread -lgtest_main
host:mq_host.cc ../mqcommon/mes.pb.cc
	g++ -o $@ $^ -std=c++11 -lsqlite3 -lprotobuf -lgtest -lpthread -lgtest_main
clean:
	rm exchange queue message host bind
exchange:mq_exchange.cc ../mqcommon/mes.pb.cc
	g++ -o $@ $^ -std=c++11 -lsqlite3 -lprotobuf -lgtest  -lpthread #-lgtest_main
clean:
	rm exchange
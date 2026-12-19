all:dict_server.exe dict_client.exe
dict_server.exe:dict_server.cpp
	g++ -o dict_server.exe dict_server.cpp -std=c++11 -I../include -L../lib -lmuduo_net -lmuduo_base
dict_client.exe:dict_client.cpp
	g++ -o dict_client.exe dict_client.cpp -std=c++11 -I../include -L../lib -lmuduo_net -lmuduo_base

.PHONY:clean
clean:
	rm dict_server.exe dict_client.exe
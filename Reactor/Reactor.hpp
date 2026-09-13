#pragma once
#include<sys/epoll.h>
#include<unordered_map>
#include<vector>
#include"Epoll.hpp"
#include<algorithm>

#include"InetAddr.hpp"
#include"Connection.hpp"
#include"log.hpp"
#include"Protocol.hpp"
#include"Socket.hpp"

#define NUM 1024
#define TIME_OUT 10000
class Reactor
{
public:
    Reactor()
        :_start(true)
        ,_epoll(std::make_unique<Epoll>())
        ,_map()
    {
        
    }
    ~Reactor()
    {

    }

    void start()
    {
        while(_start)
        {
            loop();
        }
    }
    
    void loop()
    {
        dispatechEvents();
    }

    void dispatechEvents()
    {
        int ret = _epoll->eventWait(_revents,NUM,TIME_OUT);
        if(ret>=0)
        {
            for(int i=0;i<ret;i++)
            {
                //就绪事件,异常事件统一处理
                int socket = _revents[i].data.fd;
                uint32_t revent = _revents[i].events;
                if(revent &  EPOLLERR)
                    revent |= (EPOLLIN | EPOLLOUT);
                if(revent & EPOLLHUP)
                    revent |= (EPOLLIN | EPOLLOUT);
                if(revent & EPOLLIN)
                    _map[socket]->recvMessage();
                if(revent & EPOLLOUT)
                    _map[socket]->sendMessage();
            }
        }
        else if(ret == 0)
        {
            LOG(INFO,"timeout...");
        }
        else
        {
            LOG(ERROR,"Wait Error");
        }
    }
    bool addConnection(Connection& newConnection)
    {   
        newConnection._R  = this; 
        struct epoll_event event;
        event.data.fd = newConnection.getSocketFd();
        event.events = EPOLLIN | EPOLLOUT;
        _epoll->eventAdd(newConnection.getSocketFd(),&event);

        _map[newConnection.getSocketFd()] =  &newConnection;
        _connections.push_back(&newConnection);
        return true;
    }

    bool closeConnection(Connection& conn)
    {
        //1.关闭epoll关心连接
        _epoll->eventDel(conn.getSocketFd(),nullptr);
        //2.关闭文件描述符
        close(conn.getSocketFd());
        //3.删除map,vector中对应得连接
        auto it = std::find(_connections.begin(),_connections.end(),&conn);
        _connections.erase(it);
        _map.erase(conn.getSocketFd());
        return true;
    }

private:

    std::unordered_map<int,Connection*> _map;
    std::vector<Connection*> _connections;
    std::unique_ptr<Epoll> _epoll;
    struct epoll_event _revents[NUM];
    bool _start;
};

#pragma once
#include"InetAddr.hpp"
class Reactor;
class Connection
{
public:
    Connection()
    {
        _socketFd = socket(AF_INET,SOCK_STREAM,0);
    }
    Connection(int fd)
        :_socketFd(fd)
    {

    }
    ~Connection()
    {

    }
    virtual ssize_t sendMessage() = 0;
    virtual int recvMessage() = 0;
    virtual int  getSocketFd() = 0;
    virtual std::string getClientData() =  0;
protected:
    int _socketFd;
    InetAddr _client;
public:
    Reactor* _R;
};



#pragma once

#include"log.hpp"
#include"Connection.hpp"
#include"IOManage.hpp"
class Listen : public Connection
{
public:
    Listen()
    {
        
    }
    Listen(int fd,Hander_t hander_t)
        :Connection(fd)
        ,_hander_t(hander_t)
    {

    }
    ~Listen()
    {

    }
    ssize_t sendMessage() override
    {
        return 0;
    }
    
    int recvMessage() override
    {
       //到达这里说明事件已经准备就绪了,可以直接进行事件处理
        int newFd = accept(_socketFd,_client.getSockAddrIn(),_client.getLenAddress());
        LOG(INFO,"Get a new link!,socket is %d,addr:%s",_socketFd,_client.tostring().c_str());
        if(newFd < 0)  
        {
            LOG(INFO,"Accept error!"); 
            return false;
        }
        else
        {
            //接收并且添加到_map之中
            IOManage* io = new IOManage(newFd,_hander_t);
            _R->addConnection(*io);
            return  true;
        }
        return true;
    }


    int getSocketFd() override
    {
        return _socketFd;

    }
 
    std::string getClientData() override
    {
        return "";
    }
    
protected:
    Hander_t _hander_t;

};

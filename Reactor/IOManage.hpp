#pragma once
#include"Connection.hpp"
using  Hander_t = std::function<std::string(std::string&)>;

class IOManage : public Connection
{
public:
    IOManage()
    {

    }
    IOManage(int fd,Hander_t hander_t)
        :Connection(fd)
        ,_hander_t(hander_t)
    {
    }
    ssize_t sendMessage() override
    {
        while (true)
        {
            
            ssize_t ret = send(_socketFd, _outbuffer.c_str(), _outbuffer.size(), 0);
            if (ret > 0)
            {
                LOG(INFO, "Send a message!");
            }
            else if (ret == EINTR || ret == EAGAIN)
            {
                continue;
            }
            else
            {
                LOG(DEBUG,"Send a message error!");
            }
        }
    }

    int recvMessage() override
    {
        while(true)
        {
            char buffer[1024];
            memset(&buffer,0,sizeof(buffer));
            ssize_t ret = recv(_socketFd,buffer,sizeof(buffer)-1,0);
            _inbuffer += buffer;
            if(ret > 0)
            {
                LOG(INFO,"Get a message!");
            }
            else if(ret == 0)
            {
                _R->closeConnection(*this);
            }
            else if(ret == EINTR || ret == EAGAIN)
            {
                continue;
            }
            else
            {
                LOG(ERROR,"Send a message error!");
            }
        }
        if(_hander_t) 
            _outbuffer += _hander_t(_inbuffer);
    }

    std::string getClientData()  override
    {
        return "";
    }

    
    int  getSocketFd() override
    {
        return  0;
    }
private:
    std::string _outbuffer;
    std::string _inbuffer;
    Hander_t _hander_t;
};
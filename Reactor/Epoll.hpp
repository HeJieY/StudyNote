#pragma once
#include<sys/epoll.h>

class Epoll
{
public:
    Epoll()
        :_epollFd(epoll_create1(0))
    {

    }
    ~Epoll()
    {

    }
    int eventMod(int fd,struct epoll_event* event)
    {
        return eventCtl(EPOLL_CTL_MOD,fd,event);
    }

    int  eventAdd(int fd,struct epoll_event* event)
    {
       return eventCtl(EPOLL_CTL_ADD,fd,event);
    }

    int eventDel(int fd,struct epoll_event* event)
    {
       return eventCtl(EPOLL_CTL_DEL,fd,event);
    }
    
    int eventCtl(int op,int fd,struct epoll_event* event)
    {
    return epoll_ctl(_epollFd,op,fd,event);
    }

    int eventWait(struct epoll_event* events,const int& num,const int& timeout)
    {
       return epoll_wait(_epollFd,events,num,timeout);
    }

private:
    int _epollFd;
};
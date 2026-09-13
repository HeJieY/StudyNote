#include "Reactor.hpp"
#include "Listen.hpp"
#include "IOManage.hpp"
#include"Calculator.hpp"
int main()
{
    //1.创建一个计算器 
    std::unique_ptr<Calculator> cal = std::make_unique<Calculator>();

    //2.协议
    std::unique_ptr<Protocol> protocol = std::make_unique<Protocol>([&cal](Request req)->Response{
        return cal->Execute(req);
    });

    //3.创建Recator
    std::shared_ptr<Reactor> R = std::make_shared<Reactor>();

    //4.创建listen套接字并加入管理之中
    std::unique_ptr<Socket> listen = std::make_unique<TcpSocket>();
    InetAddr host("127.0.0.1",8081);
    listen->buildTcpSocket(host);
    Connection* listener = new Listen(listen->getSocketFd(),[&protocol](std::string& inbuffer)
    -> std::string{
        return protocol->parseRequest(inbuffer);
    });
    R->addConnection(*listener); 
    //5.启动服务器
    R->start();
    
    return 0;
}



//勘误:
//1. 避免头文件循环包含导致错误
//2. map值不可以存纯虚类,因为虚类无法生成示例对象
//正确做法:改为使用智能指针/指针,因为指针可用调用派生类发生多态
//3.find函数逻辑:底层是迭代器*it == value的比较

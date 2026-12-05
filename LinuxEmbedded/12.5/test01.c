#include<fcntl.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <linux/input.h>
#include <poll.h>
int main(int argc,char* argv[])
{
    struct input_event event;
    char *ev_names[] = {
		"EV_SYN ",
		"EV_KEY ",
		"EV_REL ",
		"EV_ABS ",
		"EV_MSC ",
		"EV_SW	",
		"NULL ",
		"NULL ",
		"NULL ",
		"NULL ",
		"NULL ",
		"NULL ",
		"NULL ",
		"NULL ",
		"NULL ",
		"NULL ",
		"NULL ",
		"EV_LED ",
		"EV_SND ",
		"NULL ",
		"EV_REP ",
		"EV_FF	",
		"EV_PWR ",
		};

    struct input_id id;
    unsigned int event_bit[2];
    if(argc != 2)
    {
        printf("Usage: ./exe /dev/input/?");
        return 0;
    }
    int fd = open(argv[1],O_RDWR);
    if(fd < 0)
    {
        printf("open fd error!");
        return 0;
    }
    int ret = ioctl(fd,EVIOCGID,&id);
    if(ret < 0)    
    {
        printf("error");
    }
    printf("bustype=%x\n",id.bustype);
    printf("product=%x\n",id.product); 
    printf("vendor=%x\n",id.vendor);
    printf("version=%x\n",id.version);
    //&数组名是整个数组地址不是二级指针
    int len = ioctl(fd, EVIOCGBIT(0,sizeof(event_bit)),&event_bit);//这里是去读取该设备支持的事件类型也就是EV,而EV是由一个long数组具体大小取决于架构32位/64位
    for(int i;i<len;i++)
    {
        //步长变为1
        unsigned char bit_map = ((unsigned char*)event_bit)[i];
        for(int bit;bit<8;bit++)
        {
            //11101
            //00001
            if(bit_map & (1<<bit))//1左移对应bit位 
            {
                printf("%s\n",ev_names[i*8+bit_map]);
                fflush(stdout);
            }

        }
    }
    //input_event是一个硬件程序响应后会上报该结构体,默认情况是阻塞的
    
    struct pollfd pfd;
    pfd.fd = fd;
    pfd.revents = 0;
    pfd.events |= POLLIN;
    poll(&pfd, 1, -1);
    while(1)
    {
        if(pfd.revents&=POLLIN)
        {
           read(fd,&event,sizeof(event)); 
           printf("get event: type = 0x%x, code = 0x%x, value = 0x%x\n", event.type, event.code, event.value);
        }
    }
    
    return 0;
} 
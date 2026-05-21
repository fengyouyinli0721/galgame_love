#include<iostream>
#include<string>
#include<vector>
#include<cstdlib>
#include<unistd.h>
#include<sys/types.h>
#include<sys/wait.h>
#include<functional>

//描述一个管道
class channel
{
    public:
    channel(int wfd,int pid)
    :_wfd(wfd)
    ,_pid(pid)
    {}
    //让父进程给子进程输入操作指令
    void send(int cmd)
    {
        write(_wfd,&cmd,sizeof(cmd));
    }
    private:
    //管道的写端
    int _wfd;
    //子进程的pid
    int _pid;
}
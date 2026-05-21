#include<iostream>
#include<string>
#include<vector>
#include<cstdlib>
#include<unistd.h>
#include<sys/types.h>
#include<sys/wait.h>
#include<functional>
#include<ctime>
using namespace std;
//描述一个管道
class channel
{
    public:
    channel(int wfd,int pid)
    :_wfd(wfd)
    ,_pid(pid)
    {}
    //让父进程给子进程输入操作指令
    void _send(int cmd)
    {
        write(_wfd,&cmd,sizeof(cmd));
    }
    //关闭写端就能顺便让子进程关闭了
    void _close()
    {
        close(_wfd);
    }
    pid_t _getpid()
    {
        return _pid;
    }
    int _getwfd()
    {
        return _wfd;
    }
    private:
    //管道的写端
    int _wfd;
    //子进程的pid
    int _pid;
};

using task_t = function<void()>;

class ProcessPool
{
    ProcessPool(int n,vector<task_t> tasks)
    :_processnum(n)
    ,_tasks(tasks)
    {}
    void Run(int cmd)
    {
        _tasks[cmd]();
    }
    void Work(int rfd)
    {
        //一直读，直到写端关闭
        while(1)
        {
            int cmd = 0;
            int n = read(rfd,&cmd,sizeof(cmd));
            if(n == sizeof(cmd))
            {
                Run(cmd);
            }
            else if(n == 0)break;
        }
    }
    //创建进程池同时用数据结构管理
    bool IntProcess()
    {
        for(int i = 0;i < _processnum;i++)
        {
            int pipefd[2] = {0};
            int n =  pipe(pipefd);
            if(n < 0)return false;
            pid_t id = fork();
            //子进程操作
            if(id == 0)
            {
                //先关闭之前父进程的所有写端
                for(auto& ch:_channels)
                {
                    close(ch._getwfd());
                }
                close(pipefd[1]);
                Work(pipefd[0]);
                exit(0);
            }
            //父进程操作
            close(pipefd[0]);
            _channels.emplace_back(pipefd[1],id);
        }
        return true;
    }   
    srand(time(NULL));
    int SelectTask()
    {
        return rand()%_tasks.size();
    }
    void SendMisson(int count)
    {
        //分发给哪个子进程
        int who = 0;
        //分发多少次
        int num = count;
        while(num--)
        {
            //任务对应的任务码
            int task = SelectTask();
            channel& cur = _channels[who++];
            who %= _channels.size();
            cur._send(task);
        }
    }
    void CleanProcessPool()
    {
        for(auto& e:_channels)
        {
            e._close();
            pid_t id = waitpid(e._getpid(),NULL,0);
        }
    }
    private:
    vector<channel> _channels;
    int _processnum;
    vector<task_t> _tasks;
}

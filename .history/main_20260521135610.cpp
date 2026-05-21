#include"pipe.hpp"

vector<task_t> __tasks;

int main()
{
    srand(time(nullptr));
    __tasks.push_back([](){cout << "fuck " << getpid() << endl;});
    __tasks.push_back([](){cout << "love " << getpid() << endl;});
    __tasks.push_back([](){cout << "shit " << getpid() << endl;});
    __tasks.push_back([](){cout << "shock " << getpid() << endl;});
    ProcessPool*  test = new ProcessPool(5,__tasks);
    test->IntProcess();
    test->SendMisson(10);
    test->CleanProcessPool();
    delete test;
    return 0;
}
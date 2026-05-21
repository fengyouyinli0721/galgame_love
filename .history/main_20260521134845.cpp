#include"pipe.hpp"

vector<task_t> tasks;

int main()
{
    tasks.push_back([](){cout << "fuck " << getpid() << endl;});
    tasks.push_back([](){cout << "love " << getpid() << endl;});
    tasks.push_back([](){cout << "shit " << getpid() << endl;});
    tasks.push_back([](){cout << "shock " << getpid() << endl;});
    ProcessPool*  test = new(5,tasks);
    test->IntProcess();
    test->SendMisson();
    test->CleanProcessPool();
    delete test;
    return 0;
}
#include <chrono>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>

using namespace std;

std::mutex m;

void Func(string name)
{
    long double i = 0;

    auto start = chrono::steady_clock::now();
    while (chrono::steady_clock::now() - start < chrono::seconds(1))
    {
        i += 1e-9L;
    }

    m.lock();
    std::cout << name << ": " << i << std::endl;
    m.unlock();
}

int main()
{
    std::thread thread1(Func, "t1");
    std::thread thread2(Func, "t2");
    std::thread thread3(Func, "t3");
    thread1.join();
    thread2.join();
    thread3.join();
}
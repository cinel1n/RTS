#include <chrono>
#include <iostream>
#include <string>
#include <thread>

using namespace std;

unsigned long long factorial(int n)
{
    unsigned long long result = 1;
    for (int i = 2; i <= n; i++)
        result *= i;
    return result;
}

void Func(string name)
{
    for (int k = 0; k < 10000000; k++)
        factorial(10);
}

int main()
{
    //  два потока
    auto start = chrono::steady_clock::now();

    std::thread thread1(Func, "t1");
    std::thread thread2(Func, "t2");
    thread1.join();
    thread2.join();

    chrono::duration<double> parallel = chrono::steady_clock::now() - start;
    cout << "два потока " << parallel.count() << endl;

    // два вызова подряд
    start = chrono::steady_clock::now();

    Func("t1");
    Func("t2");
    
    chrono::duration<double> sequential = chrono::steady_clock::now() - start;
    cout << "два последовательных вызова " << sequential.count() << endl;
}
#include <iostream>
#include <time.h>

unsigned long long factorial(int n)
{
    unsigned long long result = 1;
    for (int i = 2; i <= n; i++)
        result *= i;
    return result;
}

int main()
{
    clock_t start = clock();

    for (int k = 0; k < 10000000; k++)
        factorial(10);

    clock_t end = clock();
    double seconds = (double)(end - start) / CLOCKS_PER_SEC;

    std::cout << "Time: " << seconds << std::endl;
}
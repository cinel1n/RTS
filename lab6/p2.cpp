#include <chrono>
#include <coroutine>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

struct promise_type
{
    int current_value = 0;

    auto get_return_object()
    {
        return std::coroutine_handle<promise_type>::from_promise(*this);
    }
    std::suspend_always initial_suspend() { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_void() {}
    void unhandled_exception() {}

    std::suspend_always yield_value(int value)
    {
        current_value = value;
        return {};
    }
};

struct task
{
    std::coroutine_handle<promise_type> handle;

    task(std::coroutine_handle<promise_type> h) : handle(h) {}
    ~task() { if (handle) handle.destroy(); }

    void resume() { handle.resume(); }
    bool done() const { return handle.done(); }
    int get_value() const { return handle.promise().current_value; }
};

namespace std
{
    template<>
    struct coroutine_traits<task, int>
    {
        using promise_type = ::promise_type;
    };
}

task work(int steps)
{
    for (int i = 1; i <= steps; i++)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(300));
        co_yield i;
    }
}

std::vector<std::string> split_letters(const std::string& s)
{
    std::vector<std::string> letters;
    size_t i = 0;
    while (i < s.size())
    {
        unsigned char c = s[i];
        size_t len = 1;                  
        if (c >= 0xF0) len = 4;
        else if (c >= 0xE0) len = 3;
        else if (c >= 0xC0) len = 2;     
        letters.push_back(s.substr(i, len));
        i += len;
    }
    return letters;
}

void draw(int step, int steps, const std::string& name)
{
    const int width = 30;
    int filled = step * width / steps;
    int percent = step * 100 / steps;

    std::vector<std::string> letters = split_letters(name);

    std::string bar;
    for (int i = 0; i < width; i++)
    {
        if (i < filled)
            bar += letters[i % letters.size()];
        else
            bar += ' ';
    }
    std::cout << "\r[" << bar << "] " << percent << "%   " << std::flush;
}

int main()
{
    const std::string name = "Дмитрий"; 
    const int steps = 10;

    task coro = work(steps);
    while (!coro.done())
    {
        coro.resume();
        draw(coro.get_value(), steps, name);
    }
    std::cout << std::endl;
}

#include <atomic>
#include <chrono>
#include <iostream>
#include <thread>

using namespace std;

// Собственный мьютекс на атомарной переменной.
// locked == false - мьютекс свободен, true - занят.
class MyMutex
{
    std::atomic<bool> locked{false};

public:
    void lock()
    {
        bool expected = false;
        // Атомарно: если locked == false, то ставим true и выходим из цикла.
        // Иначе мьютекс занят (compare_exchange запишет в expected текущее значение),
        // сбрасываем expected, отдаём процессор и пробуем снова.
        while (!locked.compare_exchange_weak(expected, true))
        {
            expected = false;
            std::this_thread::yield();
        }
    }

    void unlock()
    {
        locked.store(false);
    }
};

MyMutex m;

int dish[3];     // наггетсы на тарелках
int eaten[3];    // сколько съел каждый толстяк
bool burst[3];   // лопнул ли толстяк
int turn;        // чей ход: 0 - Кук, 1, 2, 3 - толстяки
int result;      // 0 - идёт, 1 - Кука уволили, 2 - Кук без зарплаты, 3 - Кук уволился сам

void fat_guy(int id, int gluttony)
{
    while (true)
    {
        m.lock();
        if (result != 0)
        {
            m.unlock();
            break;
        }
        if (turn == id + 1)
        {
            if (!burst[id])
            {
                dish[id] -= gluttony;
                eaten[id] += gluttony;
                if (dish[id] <= 0)
                    result = 1;
                else if (eaten[id] > 10000)
                {
                    burst[id] = true;
                    cout << "Толстяк " << id + 1 << " лопнул" << endl;
                    if (burst[0] && burst[1] && burst[2])
                        result = 2;
                }
            }
            turn = (turn + 1) % 4;  
        }
        m.unlock();
        this_thread::yield();
    }
}

void cook(int efficiency_factor)
{
    auto start = chrono::steady_clock::now();
    int round = 0;
    while (true)
    {
        m.lock();
        if (result != 0)
        {
            m.unlock();
            break;
        }
        if (chrono::steady_clock::now() - start >= chrono::seconds(5))   // 5 дней
        {
            result = 3;
            m.unlock();
            break;
        }
        if (turn == 0)
        {
            if (round > 0 && round % 10 == 0)   // 10 раундов = 1 день
                cout << "День " << round / 10 << ": тарелки " << dish[0] << " " << dish[1] << " " << dish[2] << endl;
            for (int i = 0; i < 3; i++)
                dish[i] += efficiency_factor;
            round++;
            turn = 1;
            m.unlock();
            this_thread::sleep_for(chrono::milliseconds(100));   // один раунд = 100 мс
        }
        else
        {
            m.unlock();
            this_thread::yield();
        }
    }
}

void run(const char* title, int efficiency_factor, int gluttony)
{
    cout << title << " efficiency_factor = " << efficiency_factor << ", gluttony = " << gluttony << endl;
         

    for (int i = 0; i < 3; i++)
    {
        dish[i] = 3000;
        eaten[i] = 0;
        burst[i] = false;
    }
    turn = 0;
    result = 0;

    thread t0(cook, efficiency_factor);
    thread t1(fat_guy, 0, gluttony);
    thread t2(fat_guy, 1, gluttony);
    thread t3(fat_guy, 2, gluttony);
    t0.join();
    t1.join();
    t2.join();
    t3.join();

    if (result == 1)
        cout << "Кука уволили" << endl;
    else if (result == 2)
        cout << "Кук не получил зарплату" << endl;
    else
        cout << "Кук уволился сам" << endl;
    cout << endl;
}

int main()
{
    run("Кука уволили", 10, 100);
    run("Кук не получил зарплату", 300, 300);
    run("Кук уволился сам", 3, 3);
}

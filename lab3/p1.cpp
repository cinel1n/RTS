#include <iostream>
#include <mutex>
#include <string>
#include <thread>

using namespace std;

int coins = 101;
int Bob_coins = 0;
int Tom_coins = 0;

std::mutex m;

void coin_sharing(string name, int& thief_coins, int& companion_coins)
{
    while (true)
    {
        m.lock();

        // монеты кончились, либо осталась одна и поровну у обоих
        // она достаётся покойнику
        if (coins == 0 || (coins == 1 && thief_coins == companion_coins))
        {
            m.unlock();
            break;
        }

        // берём монету только если у нас не больше, чем у подельника
        if (thief_coins <= companion_coins)
        {
            coins--;
            thief_coins++;
            std::cout << name << " :" << thief_coins << " " << companion_coins << " (осталось: " << coins << ")" << std::endl;
        }

        m.unlock();
        std::this_thread::yield();
    }
}

int main(int argc, char** argv)
{
    if (argc > 1)
        coins = std::stoi(argv[1]);

    int total = coins;

    std::thread bob(coin_sharing, "Боб", std::ref(Bob_coins), std::ref(Tom_coins));
    std::thread tom(coin_sharing, "Том", std::ref(Tom_coins), std::ref(Bob_coins));
    bob.join();
    tom.join();

    std::cout << "Боб: " << Bob_coins << ", Том: " << Tom_coins
              << ", покойнику: " << coins
              << ", всего: " << Bob_coins + Tom_coins + coins
              << " (было " << total << ")" << std::endl;
}

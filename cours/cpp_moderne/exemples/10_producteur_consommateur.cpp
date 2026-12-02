// Producteur / consommateur : std::mutex + std::condition_variable.
// Compiler : g++ -std=c++20 -O2 -pthread 10_producteur_consommateur.cpp -o prodcons
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <queue>
#include <thread>

std::mutex m;
std::condition_variable cv;
std::queue<int> file;
bool fini = false;

void producteur()
{
    for (int i = 1; i <= 5; ++i)
    {
        {
            std::scoped_lock verrou(m);
            file.push(i);
        } // on relâche le mutex AVANT de notifier
        cv.notify_one();
    }
    {
        std::scoped_lock verrou(m);
        fini = true;
    }
    cv.notify_one();
}

void consommateur()
{
    while (true)
    {
        std::unique_lock verrou(m);
        // wait() relâche le mutex, dort, puis le reprend au réveil.
        // Le prédicat protège des réveils intempestifs (spurious wakeups).
        cv.wait(verrou, [] { return !file.empty() || fini; });
        if (file.empty())
            return; // fini et plus rien à traiter
        int x = file.front();
        file.pop();
        verrou.unlock(); // traiter hors section critique
        std::cout << "reçu " << x << '\n';
    }
}

int main()
{
    std::jthread c(consommateur);
    std::jthread p(producteur);
}

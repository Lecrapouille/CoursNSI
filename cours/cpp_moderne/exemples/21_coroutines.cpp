// Multitâche coopératif en C++20 : coroutines + petit ordonnanceur tourniquet.
// Un seul thread ! Chaque tâche rend la main avec co_await suspend.
// Compiler : g++ -std=c++20 -O2 21_coroutines.cpp -o coroutines
#include <coroutine>
#include <deque>
#include <iostream>
#include <string>

struct Tache
{
    struct promise_type
    {
        Tache get_return_object() { return Tache{std::coroutine_handle<promise_type>::from_promise(*this)}; }
        std::suspend_always initial_suspend() noexcept { return {}; } // créée en pause
        std::suspend_always final_suspend() noexcept { return {}; }   // garder l'état à la fin
        void return_void() {}
        void unhandled_exception() { std::terminate(); }
    };
    std::coroutine_handle<promise_type> handle;
};

std::suspend_always suspend; // co_await suspend : « je rends la main »

Tache tache(std::string nom, int n)
{
    for (int i = 0; i < n; ++i)
    {
        std::cout << nom << " : étape " << i << '\n';
        co_await suspend;           // équivalent du yield Python
    }
}

int main()
{
    std::deque<std::coroutine_handle<>> file{tache("A", 3).handle, tache("B", 2).handle};
    while (!file.empty())           // ordonnanceur tourniquet
    {
        auto t = file.front();
        file.pop_front();
        t.resume();                 // reprendre t jusqu'à son prochain co_await
        if (t.done())
            t.destroy();            // finie : libérer son état
        else
            file.push_back(t);      // pas finie : en fin de file
    }
}

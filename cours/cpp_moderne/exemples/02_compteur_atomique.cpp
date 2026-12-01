// Correction : compteur atomique, ordre relaxed suffisant.
// Compiler : g++ -std=c++20 -O2 -pthread 02_compteur_atomique.cpp -o compteur
#include <atomic>
#include <iostream>
#include <thread>

std::atomic<int> compteur{0};

void travailler()
{
    for (int i = 0; i < 1'000'000; ++i)
        compteur.fetch_add(1, std::memory_order_relaxed);
}

int main()
{
    {
        std::jthread t1(travailler);
        std::jthread t2(travailler);
    } // join() automatique : il synchronise avec la fin des threads
    std::cout << "compteur = " << compteur.load(std::memory_order_relaxed) << '\n';
}

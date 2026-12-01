// Boucle CAS : lock-free mais pas wait-free.
// Compiler : g++ -std=c++20 -O2 -pthread 07_cas_loop.cpp -o cas
#include <atomic>
#include <iostream>
#include <thread>
#include <vector>

std::atomic<int> maximum{0};

void mettre_a_jour_max(int valeur)
{
    int courant = maximum.load(std::memory_order_relaxed);
    while (courant < valeur &&
           !maximum.compare_exchange_weak(courant, valeur,
                                          std::memory_order_relaxed))
    {
        // échec : un autre thread a modifié maximum, 'courant' a été
        // rechargé avec la nouvelle valeur -> on réessaie
    }
}

int main()
{
    {
        std::vector<std::jthread> threads;
        for (int t = 0; t < 8; ++t)
            threads.emplace_back([t] {
                for (int i = 0; i < 100'000; ++i)
                    mettre_a_jour_max(i * 8 + t);
            });
    }
    std::cout << "maximum = " << maximum << " (attendu " << 99'999 * 8 + 7 << ")\n";
}

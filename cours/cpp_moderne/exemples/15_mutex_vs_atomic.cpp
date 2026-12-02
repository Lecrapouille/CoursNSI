// Coût comparé : incrémenter un compteur avec un mutex ou un atomique.
// Compiler : g++ -std=c++20 -O2 -pthread 15_mutex_vs_atomic.cpp -o mutex_vs_atomic
#include <atomic>
#include <chrono>
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

constexpr long N = 10'000'000;

template <typename F>
double mesurer_ns(int nb_threads, F incrementer)
{
    auto debut = std::chrono::steady_clock::now();
    {
        std::vector<std::jthread> threads;
        for (int t = 0; t < nb_threads; ++t)
            threads.emplace_back([&] { for (long i = 0; i < N / nb_threads; ++i) incrementer(); });
    }
    auto fin = std::chrono::steady_clock::now();
    return std::chrono::duration<double, std::nano>(fin - debut).count() / N;
}

int main()
{
    std::mutex m;
    long compteur = 0;
    std::atomic<long> compteur_atomique{0};

    for (int nb : {1, 4})
    {
        double t_mutex = mesurer_ns(nb, [&] { std::lock_guard l(m); ++compteur; });
        double t_atom  = mesurer_ns(nb, [&] { compteur_atomique.fetch_add(1, std::memory_order_relaxed); });
        std::cout << nb << " thread(s) : mutex " << t_mutex << " ns/op, atomique "
                  << t_atom << " ns/op\n";
    }
}

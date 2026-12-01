// Store buffering : acquire/release autorise r1 == r2 == 0, seq_cst l'interdit.
// Compiler : g++ -std=c++20 -O2 -pthread 04_store_buffering.cpp -o sb
#include <atomic>
#include <iostream>
#include <thread>

constexpr auto STORE = std::memory_order_release; // essayer seq_cst
constexpr auto LOAD  = std::memory_order_acquire; // essayer seq_cst

std::atomic<int> x{0}, y{0};
int r1 = 0, r2 = 0;

int main()
{
    int les_deux_a_zero = 0;
    for (int i = 0; i < 200'000; ++i)
    {
        x.store(0); y.store(0);
        std::atomic<int> depart{0};
        std::thread a([&] { depart.fetch_add(1); while (depart.load() < 2) {}
                            x.store(1, STORE); r1 = y.load(LOAD); });
        std::thread b([&] { depart.fetch_add(1); while (depart.load() < 2) {}
                            y.store(1, STORE); r2 = x.load(LOAD); });
        a.join(); b.join();
        if (r1 == 0 && r2 == 0)
            ++les_deux_a_zero;
    }
    std::cout << "r1 == r2 == 0 observé " << les_deux_a_zero << " fois\n";
}

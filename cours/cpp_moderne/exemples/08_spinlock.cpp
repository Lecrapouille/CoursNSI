// Spinlock minimal : exchange(acquire) pour prendre, store(release) pour rendre.
// Compiler : g++ -std=c++20 -O2 -pthread 08_spinlock.cpp -o spinlock
#include <atomic>
#include <iostream>
#include <thread>

class Spinlock
{
public:
    void lock()
    {
        while (m_pris.exchange(true, std::memory_order_acquire))
            while (m_pris.load(std::memory_order_relaxed))
                ; // attend sans écrire (moins de trafic de cache)
    }
    void unlock() { m_pris.store(false, std::memory_order_release); }

private:
    std::atomic<bool> m_pris{false};
};

Spinlock verrou;
long total = 0; // protégé par verrou

int main()
{
    {
        std::jthread t1([] { for (int i = 0; i < 1'000'000; ++i) { verrou.lock(); ++total; verrou.unlock(); } });
        std::jthread t2([] { for (int i = 0; i < 1'000'000; ++i) { verrou.lock(); ++total; verrou.unlock(); } });
    }
    std::cout << "total = " << total << '\n';
}

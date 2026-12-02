// Mutex POSIX avec héritage de priorité (contre l'inversion de priorité).
// std::mutex ne propose pas cette option : on passe par pthread.
// Compiler : g++ -std=c++20 -O2 -pthread 12_heritage_priorite.cpp -o heritage
#include <pthread.h>
#include <cstdio>

class MutexPI
{
public:
    MutexPI()
    {
        pthread_mutexattr_t attr;
        pthread_mutexattr_init(&attr);
        pthread_mutexattr_setprotocol(&attr, PTHREAD_PRIO_INHERIT);
        pthread_mutex_init(&m_mutex, &attr);
        pthread_mutexattr_destroy(&attr);
    }
    ~MutexPI() { pthread_mutex_destroy(&m_mutex); }
    MutexPI(const MutexPI&) = delete;
    MutexPI& operator=(const MutexPI&) = delete;

    // lock()/unlock() : compatible avec std::scoped_lock et std::unique_lock
    void lock()   { pthread_mutex_lock(&m_mutex); }
    void unlock() { pthread_mutex_unlock(&m_mutex); }

private:
    pthread_mutex_t m_mutex;
};

#include <mutex>
#include <thread>

MutexPI capteur_mutex;
int mesure = 0;

int main()
{
    std::jthread t([] { std::scoped_lock l(capteur_mutex); mesure = 42; });
    t.join();
    std::scoped_lock l(capteur_mutex);
    std::printf("mesure = %d\n", mesure);
}

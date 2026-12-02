// Configurer un std::jthread avec les API POSIX AVANT qu'il ne commence son travail.
// Compiler : g++ -std=c++20 -O2 -pthread 16_configurer_thread.cpp -o configurer
// Lancer   : ./configurer   puis   sudo ./configurer
#include <pthread.h>
#include <sched.h>
#include <cstring>
#include <iostream>
#include <latch>
#include <thread>

void afficher_config(const char* qui)
{
    int politique;
    sched_param p{};
    pthread_getschedparam(pthread_self(), &politique, &p);
    char nom[16];
    pthread_getname_np(pthread_self(), nom, sizeof nom);
    std::cout << qui << " : nom=" << nom
              << " politique=" << (politique == SCHED_FIFO ? "SCHED_FIFO" : "SCHED_OTHER")
              << " priorite=" << p.sched_priority
              << " cpu=" << sched_getcpu() << '\n';
}

int main()
{
    std::latch configure{1};

    std::jthread moteur([&] {
        configure.wait();            // attendre la fin de la configuration
        afficher_config("moteur");   // ... puis la boucle temps réel
    });

    pthread_t h = moteur.native_handle();

    // 1. Nom (15 caractères max) : visible dans top -H, ps -L, gdb
    pthread_setname_np(h, "moteur");

    // 2. Épingler sur le CPU 1
    cpu_set_t cpus;
    CPU_ZERO(&cpus);
    CPU_SET(1, &cpus);
    if (int err = pthread_setaffinity_np(h, sizeof cpus, &cpus))
        std::cerr << "affinité : " << std::strerror(err) << '\n';

    // 3. Politique et priorité
    sched_param p{};
    p.sched_priority = 80; // entre sched_get_priority_min(SCHED_FIFO) et ..._max
    if (int err = pthread_setschedparam(h, SCHED_FIFO, &p))
        std::cerr << "SCHED_FIFO : " << std::strerror(err) << " (sudo ?)\n";

    std::cout << "priorités SCHED_FIFO : " << sched_get_priority_min(SCHED_FIFO)
              << " à " << sched_get_priority_max(SCHED_FIFO) << '\n';
    configure.count_down();          // feu vert
}

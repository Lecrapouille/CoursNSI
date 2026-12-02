// Tâche périodique temps réel sous Linux (POSIX) : SCHED_FIFO + mlockall + clock_nanosleep.
// Compiler : g++ -std=c++20 -O2 -pthread 11_tache_periodique_rt.cpp -o rt
// Lancer   : sudo ./rt     (ou : sudo setcap cap_sys_nice,cap_ipc_lock+ep ./rt)
#include <pthread.h>
#include <sched.h>
#include <sys/mman.h>
#include <time.h>
#include <cstdio>
#include <cstring>

constexpr long PERIODE_NS = 1'000'000; // 1 ms
constexpr int  TOURS      = 1000;

static void ajouter_ns(timespec& t, long ns)
{
    t.tv_nsec += ns;
    while (t.tv_nsec >= 1'000'000'000) { t.tv_nsec -= 1'000'000'000; ++t.tv_sec; }
}

static long ecart_ns(const timespec& a, const timespec& b)
{
    return (a.tv_sec - b.tv_sec) * 1'000'000'000L + (a.tv_nsec - b.tv_nsec);
}

void* tache(void*)
{
    timespec prochain, maintenant;
    clock_gettime(CLOCK_MONOTONIC, &prochain);
    long pire = 0;
    for (int i = 0; i < TOURS; ++i)
    {
        ajouter_ns(prochain, PERIODE_NS);
        // Réveil à une date ABSOLUE : pas de dérive cumulée
        clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &prochain, nullptr);
        clock_gettime(CLOCK_MONOTONIC, &maintenant);
        long retard = ecart_ns(maintenant, prochain);
        if (retard > pire) pire = retard;
        // ... travail périodique : pas de malloc, pas de printf, pas de disque ici
    }
    std::printf("pire retard de réveil : %ld µs\n", pire / 1000);
    return nullptr;
}

int main()
{
    // 1. Verrouiller la mémoire en RAM : pas de défaut de page pendant la boucle
    if (mlockall(MCL_CURRENT | MCL_FUTURE) != 0)
        std::perror("mlockall (lancer avec sudo ?)");

    // 2. Créer un thread SCHED_FIFO de priorité 80
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 256 * 1024); // pile petite et bornée
    pthread_attr_setinheritsched(&attr, PTHREAD_EXPLICIT_SCHED);
    pthread_attr_setschedpolicy(&attr, SCHED_FIFO);
    sched_param param{};
    param.sched_priority = 80;
    pthread_attr_setschedparam(&attr, &param);

    pthread_t thread;
    int err = pthread_create(&thread, &attr, tache, nullptr);
    if (err != 0)
    {
        std::fprintf(stderr, "SCHED_FIFO refusé (%s) : repli en SCHED_OTHER\n", std::strerror(err));
        pthread_attr_setinheritsched(&attr, PTHREAD_INHERIT_SCHED);
        err = pthread_create(&thread, &attr, tache, nullptr);
        if (err != 0)
        {
            std::fprintf(stderr, "pthread_create : %s\n", std::strerror(err));
            return 1;
        }
    }
    pthread_join(thread, nullptr);
    pthread_attr_destroy(&attr);
}

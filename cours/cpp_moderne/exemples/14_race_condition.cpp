// Race condition SANS data race : chaque accès est atomique, mais la séquence
// "vérifier puis agir" ne l'est pas.
// Compiler : g++ -std=c++20 -O2 -pthread 14_race_condition.cpp -o race
#include <atomic>
#include <iostream>
#include <latch>
#include <mutex>
#include <thread>

std::atomic<int> solde{100};

bool retirer_faux(int montant)
{
    if (solde.load() >= montant)      // 1. vérifier
    {
        std::this_thread::yield();    // (élargit la fenêtre pour la démo)
        solde.fetch_sub(montant);     // 2. agir : la vérification n'est plus vraie !
        return true;
    }
    return false;
}

bool retirer_cas(int montant)         // correction : boucle compare-and-swap
{
    int courant = solde.load();
    while (courant >= montant)
        if (solde.compare_exchange_weak(courant, courant - montant))
            return true;              // personne n'a touché solde entre-temps
    return false;                     // (courant a été rechargé à chaque échec)
}

template <typename F>
int essai(F retirer)
{
    solde = 100;
    std::latch depart{2};
    {
        std::jthread a([&] { depart.arrive_and_wait(); retirer(80); });
        std::jthread b([&] { depart.arrive_and_wait(); retirer(80); });
    }
    return solde.load();
}

int main()
{
    int negatifs = 0;
    for (int i = 0; i < 10'000; ++i)
        if (essai(retirer_faux) < 0) ++negatifs;
    std::cout << "version fausse : solde négatif " << negatifs << " fois sur 10000\n";

    negatifs = 0;
    for (int i = 0; i < 10'000; ++i)
        if (essai(retirer_cas) < 0) ++negatifs;
    std::cout << "version CAS    : solde négatif " << negatifs << " fois sur 10000\n";
}

// File SPSC (1 producteur, 1 consommateur) sur tampon circulaire préalloué.
// Pas d'allocation, pas de mutex : utilisable dans une boucle temps réel.
// Compiler : g++ -std=c++20 -O2 -pthread 13_spsc_ring_buffer.cpp -o spsc
#include <array>
#include <atomic>
#include <cstddef>
#include <iostream>
#include <optional>
#include <thread>

template <typename T, std::size_t N>
class SpscQueue
{
public:
    // Appelé UNIQUEMENT par le producteur. Ne bloque jamais.
    bool push(const T& valeur)
    {
        const std::size_t tete = m_tete.load(std::memory_order_relaxed);
        const std::size_t suivant = (tete + 1) % N;
        if (suivant == m_queue.load(std::memory_order_acquire))
            return false;                                  // pleine
        m_cases[tete] = valeur;                            // 1. écrire la donnée
        m_tete.store(suivant, std::memory_order_release);  // 2. la publier
        return true;
    }

    // Appelé UNIQUEMENT par le consommateur. Ne bloque jamais.
    std::optional<T> pop()
    {
        const std::size_t queue = m_queue.load(std::memory_order_relaxed);
        if (queue == m_tete.load(std::memory_order_acquire))
            return std::nullopt;                           // vide
        T valeur = m_cases[queue];
        m_queue.store((queue + 1) % N, std::memory_order_release); // libérer la case
        return valeur;
    }

private:
    std::array<T, N> m_cases{};
    std::atomic<std::size_t> m_tete{0};  // prochaine case à écrire
    std::atomic<std::size_t> m_queue{0}; // prochaine case à lire
};

struct Mesure { int cycle; double position; };

int main()
{
    SpscQueue<Mesure, 64> telemetrie;
    constexpr int CYCLES = 100'000;
    std::atomic<bool> fini{false};
    int perdues = 0; // lu par main après join() : pas de data race
    long recues = 0;

    {
        std::jthread controle([&] {      // thread "temps réel" : ne bloque jamais
            for (int i = 0; i < CYCLES; ++i)
                if (!telemetrie.push({i, i * 0.001}))
                    ++perdues;           // file pleine : on perd et on compte
            fini.store(true, std::memory_order_release);
        });

        std::jthread journal([&] {       // thread non temps réel
            while (true)
            {
                const bool termine = fini.load(std::memory_order_acquire);
                if (auto m = telemetrie.pop())
                    ++recues;            // ici : écrire m->position dans un fichier…
                else if (termine)
                    break;               // producteur fini ET file vide
            }
        });
    } // join des deux threads

    std::cout << "reçues : " << recues << ", perdues : " << perdues
              << ", total : " << recues + perdues << " / " << CYCLES << '\n';
}

// Détecter un interblocage À L'EXÉCUTION, avant qu'il ne se produise :
//   1. mutex hiérarchique : chaque mutex a un niveau ; on doit les prendre
//      par niveaux strictement décroissants, sinon arrêt immédiat avec un message.
//   2. try_lock_for : ne jamais attendre sans fin ; au-delà d'un délai, on signale.
// Compiler : g++ -std=c++20 -g -O2 -pthread 23_mutex_hierarchique.cpp -o hierarchique
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <mutex>
#include <thread>

using namespace std::chrono_literals;

class MutexHierarchique
{
public:
    MutexHierarchique(unsigned niveau, const char* nom) : m_niveau(niveau), m_nom(nom) {}

    void lock()
    {
        verifier();
        m_mutex.lock();
        prendre();
    }

    void unlock()
    {
        s_niveau_courant = m_precedent;   // on revient au niveau d'avant
        m_mutex.unlock();
    }

    bool try_lock()
    {
        verifier();
        if (!m_mutex.try_lock())
            return false;
        prendre();
        return true;
    }

private:
    void verifier() const
    {
        if (m_niveau >= s_niveau_courant)
        {
            std::fprintf(stderr, "💥 ordre des mutex violé : '%s' (niveau %u) pris alors "
                                 "que le thread tient déjà un niveau %u\n",
                         m_nom, m_niveau, s_niveau_courant);
            std::fflush(stdout);
            std::abort();                 // en test : on veut un arrêt net + core dump
        }
    }

    void prendre()
    {
        m_precedent = s_niveau_courant;
        s_niveau_courant = m_niveau;
    }

    std::mutex m_mutex;
    const unsigned m_niveau;
    const char* m_nom;
    unsigned m_precedent = 0;
    static thread_local unsigned s_niveau_courant;   // un par thread
};

thread_local unsigned MutexHierarchique::s_niveau_courant = ~0u;   // « rien tenu »

MutexHierarchique bras(200, "bras");       // règle : bras AVANT camera
MutexHierarchique camera(100, "camera");

void saisir()
{
    std::scoped_lock l1(bras);
    std::scoped_lock l2(camera);           // 200 → 100 : OK
    std::puts("saisir : OK");
}

void calibrer()
{
    std::scoped_lock l1(camera);
    std::scoped_lock l2(bras);             // 100 → 200 : violation détectée, même sans conflit
    std::puts("calibrer : OK");
}

// Variante 2 : une attente bornée transforme un blocage silencieux en erreur visible.
std::timed_mutex journal;

void ecrire_journal()
{
    std::unique_lock l(journal, 50ms);     // try_lock_for(50 ms)
    if (!l.owns_lock())
    {
        std::fputs("⏰ journal bloqué depuis 50 ms : interblocage probable\n", stderr);
        return;                            // en RT : mode dégradé plutôt que d'attendre
    }
    std::puts("journal : OK");
}

int main()
{
    {
        std::lock_guard bloque(journal);   // quelqu'un tient le journal trop longtemps
        std::jthread t(ecrire_journal);
    }
    std::jthread(saisir).join();
    std::jthread(calibrer).join();         // s'arrête ici avec un message clair
}

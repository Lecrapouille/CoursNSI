// Défauts de page : le premier accès à une mémoire fraîchement allouée coûte cher.
// Compiler : g++ -std=c++20 -O2 17_defauts_de_page.cpp -o defauts
#include <sys/mman.h>
#include <sys/resource.h>
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <iostream>

long defauts_mineurs()
{
    rusage u{};
    getrusage(RUSAGE_SELF, &u);
    return u.ru_minflt;
}

void toucher(char* p, std::size_t taille, const char* titre)
{
    long avant = defauts_mineurs();
    auto t0 = std::chrono::steady_clock::now();
    for (std::size_t i = 0; i < taille; i += 4096)
        p[i] = 1;                                   // un octet par page de 4 Kio
    auto t1 = std::chrono::steady_clock::now();
    std::cout << titre << " : " << defauts_mineurs() - avant << " défauts de page, "
              << std::chrono::duration<double, std::milli>(t1 - t0).count() << " ms\n";
}

int main()
{
    constexpr std::size_t TAILLE = 256 * 1024 * 1024; // 256 Mio
    char* p = static_cast<char*>(std::malloc(TAILLE));
    if (p == nullptr) return 1;
    toucher(p, TAILLE, "1er passage");
    toucher(p, TAILLE, "2e passage ");
    std::free(p);

    // Sans root, la mémoire verrouillable est limitée (ulimit -l, souvent 8 Mio) :
    // on teste donc mlockall avec un petit bloc.
    constexpr std::size_t PETIT = 1024 * 1024; // 1 Mio
    char* r = static_cast<char*>(std::malloc(PETIT));
    toucher(r, PETIT, "1 Mio sans mlockall");
    std::free(r);

    if (mlockall(MCL_CURRENT | MCL_FUTURE) == 0)
    {
        // Avec MCL_FUTURE, les nouvelles pages sont chargées et verrouillées
        // dès l'allocation : le défaut de page a lieu ici, pas dans la boucle RT.
        char* q = static_cast<char*>(std::malloc(PETIT));
        if (q == nullptr) { std::cout << "malloc refusé (limite mémoire verrouillée)\n"; return 1; }
        toucher(q, PETIT, "1 Mio avec mlockall");
        std::free(q);
    }
    else
        std::cout << "mlockall : " << std::strerror(errno) << " (limite ulimit -l, sudo ?)\n";
}

// Data race : deux threads incrémentent un int non protégé.
// Compiler : g++ -std=c++20 -O2 -pthread 01_data_race.cpp -o data_race
// Détecter  : g++ -std=c++20 -g -fsanitize=thread 01_data_race.cpp -o data_race_tsan
#include <iostream>
#include <thread>

int compteur = 0; // ⚠️ partagé, non protégé

void travailler()
{
    for (int i = 0; i < 1'000'000; ++i)
        ++compteur; // lecture + addition + écriture : 3 étapes !
}

int main()
{
    std::jthread t1(travailler);
    std::jthread t2(travailler);
    t1.join();
    t2.join();
    std::cout << "compteur = " << compteur << " (attendu 2000000)\n";
}

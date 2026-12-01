// volatile ne rend PAS ++ atomique.
// Compiler : g++ -std=c++20 -O2 -pthread 05_volatile.cpp -o volatile
#include <iostream>
#include <thread>

volatile int compteur = 0;

void travailler()
{
    for (int i = 0; i < 1'000'000; ++i)
        compteur = compteur + 1; // load ; add ; store — toujours 3 étapes
}

int main()
{
    {
        std::jthread t1(travailler);
        std::jthread t2(travailler);
    }
    std::cout << "compteur = " << compteur << " (attendu 2000000)\n";
}

// Publication unique avec release / acquire.
// Compiler : g++ -std=c++20 -O2 -pthread 03_publication.cpp -o publication
// Vérifier : g++ -std=c++20 -g -fsanitize=thread 03_publication.cpp && ./a.out
#include <atomic>
#include <cassert>
#include <iostream>
#include <thread>

std::atomic<bool> ready{false};
int data = 0; // variable ordinaire, NON atomique

void producteur()
{
    data = 42;                                    // (1)
    ready.store(true, std::memory_order_release); // (2)
}

void consommateur()
{
    while (!ready.load(std::memory_order_acquire)) // (3)
        ; // attente active
    assert(data == 42);                            // (4)
    std::cout << "data = " << data << '\n';
}

int main()
{
    std::jthread c(consommateur);
    std::jthread p(producteur);
}

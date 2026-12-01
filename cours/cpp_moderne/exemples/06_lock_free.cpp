// Une variable atomique n'est pas forcément lock-free.
// Compiler : g++ -std=c++20 -O2 -pthread 06_lock_free.cpp -o lock_free -latomic
#include <atomic>
#include <iostream>

struct Petit { int a; int b; };          //  8 octets
struct Moyen { long a; long b; };        // 16 octets
struct Gros  { int t[16]; };             // 64 octets

int main()
{
    std::atomic<int>   i{};
    std::atomic<Petit> p{};
    std::atomic<Moyen> m{};
    std::atomic<Gros>  g{};

    std::cout << std::boolalpha
              << "atomic<int>   : " << i.is_lock_free() << '\n'
              << "atomic<Petit> : " << p.is_lock_free() << '\n'
              << "atomic<Moyen> : " << m.is_lock_free() << '\n'
              << "atomic<Gros>  : " << g.is_lock_free() << '\n'
              << "always lock-free (Gros) : "
              << std::atomic<Gros>::is_always_lock_free << '\n';
}

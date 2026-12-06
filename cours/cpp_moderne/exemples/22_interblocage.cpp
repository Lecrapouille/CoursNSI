// Interblocage (deadlock) : deux mutex pris dans un ordre différent.
// Compiler : g++ -std=c++20 -g -O0 -pthread 22_interblocage.cpp -o interblocage
//
// ./interblocage          : les deux threads tournent EN MÊME TEMPS → le programme se fige.
//                           Dans un autre terminal : gdb -p $(pidof interblocage)
//                           puis : info threads / thread apply all bt
// ./interblocage seq      : les deux fonctions tournent L'UNE APRÈS L'AUTRE → pas de blocage…
//                           …mais ThreadSanitizer voit quand même l'ordre incohérent :
//                           make tsan EX=22_interblocage ARGS=seq
#include <chrono>
#include <cstring>
#include <iostream>
#include <mutex>
#include <pthread.h>
#include <thread>
#include <unistd.h>

using namespace std::chrono_literals;

std::mutex bras, camera;

void saisir()                       // ordre : bras puis camera
{
    std::lock_guard l1(bras);
    std::this_thread::sleep_for(100ms);  // élargit la fenêtre pour la démo
    std::lock_guard l2(camera);
    std::cout << "saisir : OK\n";
}

void calibrer()                     // ordre : camera puis bras ⚠️
{
    std::lock_guard l1(camera);
    std::this_thread::sleep_for(100ms);
    std::lock_guard l2(bras);
    std::cout << "calibrer : OK\n";
}

int main(int argc, char* argv[])
{
    const bool sequentiel = argc > 1 && std::strcmp(argv[1], "seq") == 0;

    if (sequentiel)
    {
        { std::jthread a(saisir); }      // a se termine avant que b ne démarre
        { std::jthread b(calibrer); }
        std::cout << "fini (cette fois-ci…)\n";
        return 0;
    }

    std::jthread a(saisir);
    std::jthread b(calibrer);
    pthread_setname_np(a.native_handle(), "saisir");    // noms visibles dans gdb, top -H
    pthread_setname_np(b.native_handle(), "calibrer");
    std::cout << "PID " << getpid() << " : si rien ne s'affiche, c'est bloqué\n";
}

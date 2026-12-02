// API std::thread / std::jthread : arguments, std::ref, arrêt coopératif.
// Compiler : g++ -std=c++20 -O2 -pthread 09_api_thread.cpp -o api_thread
#include <chrono>
#include <functional>
#include <iostream>
#include <thread>

void saluer(const std::string& nom, int fois)
{
    for (int i = 0; i < fois; ++i)
        std::cout << "Bonjour " << nom << '\n';
}

void doubler(int& x) { x *= 2; }

int main()
{
    std::cout << "Coeurs disponibles : " << std::thread::hardware_concurrency() << '\n';

    // 1. Arguments copiés dans le thread
    std::thread t1(saluer, "Alice", 2);
    t1.join(); // obligatoire avant destruction (sinon std::terminate)

    // 2. Passage par référence : std::ref
    int valeur = 21;
    std::thread t2(doubler, std::ref(valeur));
    t2.join();
    std::cout << "valeur = " << valeur << '\n'; // 42

    // 3. jthread : join automatique + demande d'arrêt
    std::jthread t3([](std::stop_token st) {
        int tours = 0;
        while (!st.stop_requested())
        {
            ++tours;
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
        std::cout << "arrêt demandé après " << tours << " tours\n";
    });
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    t3.request_stop(); // ~jthread() le ferait aussi, puis join()
}

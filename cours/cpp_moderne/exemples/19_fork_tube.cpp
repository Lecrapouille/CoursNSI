// fork() + pipe() : le fils envoie un message au père par un tube.
// Équivalent bash :  ./fils | ./pere
// Compiler : g++ -std=c++20 -O2 19_fork_tube.cpp -o fork_tube
#include <sys/wait.h>
#include <unistd.h>
#include <cstdio>
#include <cstring>

int main()
{
    int tube[2];             // tube[0] = sortie (lecture), tube[1] = entrée (écriture)
    if (pipe(tube) != 0)     // créer le tube AVANT fork : les deux processus l'héritent
    {
        std::perror("pipe");
        return 1;
    }

    pid_t pid = fork();
    if (pid == 0)            // ---- FILS : écrivain
    {
        close(tube[0]);      // il ne lit pas : fermer le bout inutile
        const char* msg = "position = 42 mm";
        write(tube[1], msg, std::strlen(msg) + 1);
        close(tube[1]);      // fin des données
        return 0;
    }

    // ---- PÈRE : lecteur
    close(tube[1]);          // il n'écrit pas (sinon read() n'aurait jamais de fin)
    char tampon[64] = {};
    ssize_t n = read(tube[0], tampon, sizeof tampon - 1); // bloque jusqu'à l'arrivée des données
    close(tube[0]);
    waitpid(pid, nullptr, 0);
    std::printf("père : reçu %zd octets du fils %d : \"%s\"\n", n, pid, tampon);
}

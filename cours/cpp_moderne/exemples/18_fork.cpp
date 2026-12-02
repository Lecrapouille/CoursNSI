// Créer un processus avec fork() : le fils est une COPIE du père.
// Compiler : g++ -std=c++20 -O2 18_fork.cpp -o fork
#include <sys/wait.h>
#include <unistd.h>
#include <cstdio>

int main()
{
    int compteur = 10;
    std::printf("avant fork : je suis %d\n", getpid());
    std::fflush(stdout); // sinon le tampon de printf serait copié et affiché deux fois

    pid_t pid = fork();  // une seule ligne… mais deux processus en ressortent

    if (pid < 0)
    {
        std::perror("fork");
        return 1;
    }
    if (pid == 0)        // ---- dans le FILS : fork() a renvoyé 0
    {
        compteur += 1;   // modifie SA copie
        std::printf("fils : PID=%d, PPID=%d, compteur=%d\n", getpid(), getppid(), compteur);
        return 0;        // le fils se termine (code de sortie 0)
    }
    // ---- dans le PÈRE : fork() a renvoyé le PID du fils
    int statut = 0;
    waitpid(pid, &statut, 0); // attendre le fils (sinon il reste "zombie")
    std::printf("père : PID=%d, mon fils %d a fini (code %d), compteur=%d\n",
                getpid(), pid, WEXITSTATUS(statut), compteur);
}

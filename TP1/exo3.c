#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
char *NBF;
char *NBS;

void handler(int sig)
{
    printf(">> SIGINT reçu par le processus [%d]\n", getpid());
    printf("JE suis protégé contre SIGINT :)\n ");
    printf("Et je vais devenir l'executable boucler pour afficher %d fois toutes les %d secondes:\n", atoi(NBF), atoi(NBS));
    execlp("./boucler", "boucler", NBS, NBF, NULL);
}

int main(int argc, char **argv)
{
    if (argc != 3)
    {
        fprintf(stderr, "Usage: Pas assez d'argument\n");
        exit(1);
    }
    NBS = argv[1];
    NBF = (argv[2]);
    struct sigaction sa;
    sa.sa_handler = handler;
    sa.sa_flags = 0;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGINT, &sa, NULL);
    for (int i = 0; i < 15; i++)
    {
        printf("[%d] Je boucle un peu ...\n", getpid());
        sleep(1);
    }

    return 0;
}
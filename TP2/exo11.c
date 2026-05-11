#include <stdio.h>
#include <stdlib.h>
#include <wait.h>
#include <unistd.h>
#include <string.h>
int NF, NS;
int envoie = 0;
int tube[2];
// int i = 0;
void handler(int sig)
{
    char *message = "Je suis ton pere";

    // for (int i = 0; i < NF; i++)
    // {
    printf("Message %d envoye\n", envoie);
    write(tube[1], message, strlen(message) + 1);
    envoie++;
    if (envoie < NF)
    {
        alarm(NS);
    }
    else
    {
        close(tube[1]);
    }
    // }
}
int main(int argc, char **argv)
{
    if (argc != 3)
    {
        fprintf(stderr, "pas assez d'argument.\n");
        exit(1);
    }

    NS = atoi(argv[1]);
    NF = atoi(argv[2]);

    // int tube[2];
    if (pipe(tube) == -1)
    {
        perror("echec du pipe");
        exit(2);
    }
    pid_t pid;
    switch (pid = fork())
    {
    case -1:
        perror("echec du fork");
        exit(2);
    case 0:
        // printf("Bonjour");
        close(tube[1]);
        char msg[50];
        while (read(tube[0], &msg, sizeof(msg)) > 0)
        {
            printf("\t fils - Recu de mon pere : %s\n", msg);
        }
        close(tube[0]);
        exit(0);
    }
    close(tube[0]);
    struct sigaction sa;
    sa.sa_handler = handler;
    sa.sa_flags = 0;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGALRM, &sa, NULL);
    alarm(NS);
    while (envoie < NF)
    {
        // tâche de fond simulée : grande boucle vide
        for (long i = 0; i < 1000000000L; i++)
            ;
        printf("Pere - je travaille en fond... (%d envois faits)\n", envoie);
    }

    int x = -1;
    do
    {
        x = wait(NULL);
    } while (x == -1);

    return 0;
}
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

/*
    IMPORTANT :
    Les deux fils partagent stdin (hérité après fork).
    Le système décide quel fils lit chaque caractère.
    => comportement non déterministe (NORMAL pour cet exercice)
*/

int NB, NBMAX;
int NB1 = 0;
int NB2 = 0;

/* Handler du père */
void handler(int sig)
{
    if (sig == SIGUSR1)
    {
        NB1 += NB;
        printf("Père [%d] - Fils 1 : total = %d caractères\n", getpid(), NB1);
    }
    else if (sig == SIGUSR2)
    {
        NB2 += NB;
        printf("Père [%d] - Fils 2 : total = %d caractères\n", getpid(), NB2);
    }
}

/* Code fils */
void codeFils(int rang)
{
    int i = 0;
    int sig = (rang == 1) ? SIGUSR1 : SIGUSR2;

    while (i < NBMAX)
    {
        getchar(); // lecture sur stdin partagé (volontaire)

        i++;

        if (i % NB == 0)
        {
            kill(getppid(), sig);
            printf("Fils %d : +%d caractères lus (i=%d)\n", rang, NB, i);
        }
    }

    printf("Fils %d terminé\n", rang);
    exit(0);
}

int main(int argc, char **argv)
{
    if (argc != 3)
    {
        fprintf(stderr, "Usage: %s NB NBMAX\n", argv[0]);
        exit(1);
    }

    NB = atoi(argv[1]);
    NBMAX = atoi(argv[2]);

    /* Installation des handlers AVANT fork */
    struct sigaction sa;
    sa.sa_handler = handler;
    sa.sa_flags = 0;
    sigemptyset(&sa.sa_mask);

    sigaction(SIGUSR1, &sa, NULL);
    sigaction(SIGUSR2, &sa, NULL);

    /* création fils 1 */
    pid_t f1 = fork();
    if (f1 == 0)
    {
        codeFils(1);
    }

    /* création fils 2 */
    pid_t f2 = fork();
    if (f2 == 0)
    {
        codeFils(2);
    }

    /* père attend ses fils */
    wait(NULL);
    wait(NULL);

    printf("Père terminé\n");

    return 0;
}
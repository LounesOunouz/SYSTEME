#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

void handler(int sig)
{
    printf(">> SIGINT reçu par le processus [%d]\n", getpid());
}

int main()
{
    pid_t pid = fork();

    if (pid < 0)
    {
        perror("fork");
        exit(1);
    }

    if (pid == 0)
    {
        // ===== FILS =====
        struct sigaction sa;
        sa.sa_handler = handler;
        sigemptyset(&sa.sa_mask);
        sa.sa_flags = 0;

        sigaction(SIGINT, &sa, NULL);

        for (int i = 0; i < 7; i++)
        {
            printf("[FILS=%d] je boucle [i=%d]\n", getpid(), i);
            sleep(1);
        }

        exit(0);
    }
    else
    {
        // ===== PERE =====
        struct sigaction sa;
        sa.sa_handler = handler;
        sigemptyset(&sa.sa_mask);
        sa.sa_flags = 0;

        sigaction(SIGINT, &sa, NULL);

        int status;
        int x;
        do
        {

            x = wait(&status);
        } while (x == -1);

        printf("[PERE=%d] Mon fils %d a terminé\n", getpid(), pid);
    }

    return 0;
}
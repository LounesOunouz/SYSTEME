#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <signal.h>
void handler(int sig)
{
    printf(">>SIGUSR1 recu par le processus [%d] \n", getpid());
}
int main(int argc, char **argv)
{
    struct sigaction sa;
    sa.sa_handler = handler;
    // sigemptyset(&sa.sa_mask);
    // sa.sa_flags = 0;
    sigaction(SIGUSR1, &sa, NULL);

    while (1)
    {
        time_t now = time(NULL);
        printf("Je suis le processus [%d], il est %s", getpid(), ctime(&now));
        sleep(1);
    }
    return 0;
}

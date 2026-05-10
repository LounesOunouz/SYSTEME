#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
int main(int argc, char **argv)
{
    if (argc != 3)
    {
        fprintf(stderr, "Usage: Pas assez d'argument .\n");
        exit(1);
    }
    int NBS = atoi(argv[1]);
    int NBF = atoi(argv[2]);
    int i = 0;
    while (i < NBF)
    {
        time_t now = time(NULL);
        printf("Mon numéro est : %d, il est %s", getpid(), ctime(&now));

        i++;
        sleep(NBS);
    }
    return 0;
}

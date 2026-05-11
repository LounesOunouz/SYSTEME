#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <wait.h>
int main(int argc, char **argv)
{
    pid_t enfant;
    // int rang = -1;
    if (argc != 3)
    {
        fprintf(stderr, "Usage , pas assez d'argyme,t");
        exit(1);
    }
    int NF = atoi(argv[1]);
    int NM = atoi(argv[2]);
    for (int i = 0; i < NF; i++)
    {
        switch (enfant = fork())
        {
        case -1:
            perror("Echec du fork");
            exit(EXIT_FAILURE);

        case 0:
            for (int j = 0; j < NM; j++)
            {
                printf("Activité rang %d : identifiant = %d.\n", i, getpid());
                sleep(1);
            }
            exit(i);
        }
        }

    for (int i = 0; i < NF; i++)
    {
        int status;
        pid_t fils = wait(&status);
        printf("Valeur retourné par le fils %d:%d\n", fils, WEXITSTATUS(status));
    }
}
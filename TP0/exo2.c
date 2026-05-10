#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <wait.h>
void enfant(int rang, int tube[])
{
    int nbBoites = 0;
    int chocolat = 0;
    int choco;
    while (read(tube[0], &choco, sizeof(int)) > 0)
    {
        chocolat++;
        if (chocolat == rang * 6)
        {
            nbBoites++;
            printf("Fils[%d] : %d  boite etrminé (%d chocolats)\n", rang, nbBoites, rang * 6);
            chocolat = 0;
        }
    }
    printf("Fils %d a produit %d boîtes\n", rang, nbBoites);
    close(tube[0]);
}

int main(int argc, char **argv)
{
    printf("Début du programme \n");
    if (argc != 4)
    {
        fprintf(stderr, "Usage: %s <arg1> <arg2>\n", argv[0]);
        exit(1);
    }

    int tube[2];
    if (pipe(tube) == -1)
    {
        perror("Échec tube :");
        exit(2);
    }
    int NF = atoi(argv[1]);
    int NB = atoi(argv[2]);
    int NS = atoi(argv[3]);
    // pid_t enfants[NF];
    for (int i = 0; i < NF; i++)
    {
        pid_t fils = fork();
        if (fils < 0)
        {
            perror("Echec du fork");
            exit(EXIT_FAILURE);
        }
        if (fils == 0)
        {
            close(tube[1]);

            enfant(i + 1, tube);
            close(tube[0]);
            exit(0);
        }
    }
    close(tube[0]);
    for (int i = 0; i < NB; i++)
    {
        sleep(NS);
        int produced = 60;
        printf("Père: produit %d chocolats\n", produced);
        for (int j = 0; j < produced; j++)
        {
            int choco = 1;
            write(tube[1], &choco, sizeof(int));
        }
    }
    close(tube[1]);
    for (int i = 0; i < NF; i++)
    {
        wait(NULL);
    }
    return 0;
}
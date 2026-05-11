#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <wait.h>
int main(int argc, char **argv)
{
    pid_t pid;
    if (argc != 4)
    {
        fprintf(stderr, "Usage , pas assez d'argyme,t");
        exit(1);
    }
    int NF = atoi(argv[1]);
    int NB = atoi(argv[2]);
    int NS = atoi(argv[3]);

    int tube[NF][2];
    for (int i = 0; i < NF; i++)
    {
        if (pipe(tube[i]) == -1)
        {
            perror("chech du pipe");
            exit(i);
        }
    }

    for (int i = 0; i < NF; i++)
    {
        int rang = i + 1;
        int chocolat = 0;
        int stock = 0;
        int totalBoites = 0;
        switch (pid = fork())
        {
        case -1:
            perror("Echec du fork");
            exit(EXIT_FAILURE);

        case 0:

            for (int j = 0; j < NF; j++)
            {
                close(tube[j][1]);
            }
            while (read(tube[i][0], &chocolat, sizeof(int)) > 0)
            {
                stock += chocolat;
                int sizeBoite = rang * 6;
                if (stock >= sizeBoite)
                {
                    totalBoites++;
                    stock = stock - sizeBoite;
                    printf("Emballage %d :nouvelle boite de %d produite.\n", i, sizeBoite);
                }
            }
            printf("Emballage %d: j'ai produit %d Boites\n", i, totalBoites);
            close(tube[i][0]);
            exit(i);
        }
    }

    // PÈRE

    // fermer lecture
    for (int i = 0; i < NF; i++)
    {
        close(tube[i][0]);
    }

    for (int cycle = 0; cycle < NB; cycle++)
    {

        int production = 60; // quantité produite à chaque cycle (exemple)

        printf("Père : cycle %d production = %d\n", cycle + 1, production);

        for (int i = 0; i < NF; i++)
        {
            write(tube[i][1], &production, sizeof(int));
        }

        sleep(NS);
    }

    // fermer écriture
    for (int i = 0; i < NF; i++)
    {
        close(tube[i][1]);
    }

    // attendre les fils
    for (int i = 0; i < NF; i++)
    {
        wait(NULL);
    }
}
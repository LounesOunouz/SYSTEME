#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <wait.h>
#include <string.h>
typedef struct s_devis
{
    char REF[2];
    int quantité;
} devis;
typedef struct s_devisReponse
{
    char REF[2];
    int quantité;
    int prix;
} devisReponse;
void enfant(int rang, int demande[], int reponse[])
{
    devis sa;
    if (read(demande[0], &sa, sizeof(struct s_devis)) > 0)
    {
        int q = sa.quantité;
        // char reference[2];
        devisReponse dr;
        dr.quantité = q;
        dr.prix = rand();
        memcpy(dr.REF, sa.REF, 2 * sizeof(char));
        write(reponse[1], &dr, sizeof(struct s_devisReponse));
        printf("Fils[%d]: j'envoie le devis avce le prix : %d\n", rang, dr.prix);
    }
}

int main(int argc, char **argv)
{
    printf("Début du programme \n");
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s <arg1> <arg2>\n", argv[0]);
        exit(1);
    }

    int demande[2];
    if (pipe(demande) == -1)
    {
        perror("Échec demande :");
        exit(1);
    }
    int reponse[2];
    if (pipe(reponse) == -1)
    {
        perror("Échec reponse :");
        exit(2);
    }
    int NF = atoi(argv[1]);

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
            close(demande[1]);
            close(reponse[0]);
            printf("[PERE] Execution de mon fils : [%d]\n", i + 1);
            enfant(i + 1, demande, reponse);

            close(demande[0]);
            close(reponse[1]);
            exit(0);
        }
    }
    close(demande[0]);
    close(reponse[1]);
    printf("[PERE]: j'envoie à mon fils le devis : \n");
    devis dd;
    dd.quantité = 2;
    dd.REF[0] = 'A';
    dd.REF[1] = 'B';
    for (int i = 0; i < NF; i++)
    {
        write(demande[1], &dd, sizeof(dd));
    }
    close(demande[1]);
    for (int i = 0; i < NF; i++)
    {
        devisReponse dr;
        read(reponse[0], &dr, sizeof(dr));

        printf("[PERE] reçu prix = %d \n", dr.prix);

        // if (dr.prix < best.prix)
        // {
        //     best = dr;
        // }
    }
    for (int i = 0; i < NF; i++)
    {
        wait(NULL);
    }
    close(reponse[0]);

    return 0;
}
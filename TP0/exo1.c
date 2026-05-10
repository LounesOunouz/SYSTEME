#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <wait.h>
int main(int argc, char **argv)
{
    printf("Début du programme \n");
    if (argc != 3)
    {
        fprintf(stderr, "Usage: %s <arg1> <arg2>\n", argv[0]);
        exit(1);
    }
    int NF = atoi(argv[1]);
    printf("NF=%d\n", NF);
    int NM = atoi(argv[2]);
    printf("NM=%d\n", NM);
    pid_t tab[20];
    int status;
    for (int i = 0; i < NF; i++)
    {
        pid_t p = fork();
        if (p == 0)
        {
            for (int j = 0; j < NM; j++)
            {
                printf("Activité rang %d : Identifiant : %d\n", i, getpid());
            }
            exit(i);
        }
        else if (p != -1) // pere
        {
            tab[i] = p;
        }
    }
    for (int i = 0; i < NF; i++)
    {
        pid_t pid = wait(&status);
        printf("veleur retourné par le fils %d:%d\n", pid, WEXITSTATUS(status));
    }
    return 0;
}
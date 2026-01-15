#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main(void) {
    int fd[2];
    pid_t pid;
    int a, b, somma;

    if (pipe(fd) == -1) {
        perror("Errore pipe");
        exit(1);
    }
    pid = fork();
    if (pid == -1) {
        perror("Errore fork");
        exit(1);
    }if (pid == 0) {

       
        read(fd[0], &a, sizeof(int));

        read(fd[0], &b, sizeof(int));
        somma = a + b;
        write(fd[1], &somma, sizeof(int));

        exit(0);
    } else {

        printf("Inserisci il primo numero: ");

        scanf("%d", &a);




        printf("Inserisci il secondo numero: ");
        scanf("%d", &b);


        write(fd[1], &a, sizeof(int));




        write(fd[1], &b, sizeof(int));

        read(fd[0], &somma, sizeof(int));
        wait(NULL);
        printf("La somma è: %d\n", somma);
    }

    return 0;
}
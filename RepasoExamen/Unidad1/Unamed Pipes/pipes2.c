#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int fd[2];
    pipe(fd);

    pid_t pid = fork();

    if (pid == 0) {
        // Proceso hijo: lee cadenas del pipe y acumula hasta recibir "+"
        close(fd[1]);
        char cad[64];
        int suma = 0;

        while (read(fd[0], cad, sizeof(cad)) > 0) {
            if (strcmp(cad, "+") == 0) {
                printf("Recibido carácter +\n");
                printf("La suma total es igual a: %d\n", suma);
                break;
            } else {
                printf("Numero a sumar: %s\n", cad);
                suma += atoi(cad);
            }
        }

        close(fd[0]);
    } else {
        // Proceso padre: pide números o "+" y los manda por el pipe
        close(fd[0]);
        char cad[64];

        while (1) {
            printf("Numero a sumar: ");
            scanf("%63s", cad);
            write(fd[1], cad, strlen(cad) + 1);

            if (strcmp(cad, "+") == 0) {
                break;
            }
        }

        close(fd[1]);
        wait(NULL);
    }
}
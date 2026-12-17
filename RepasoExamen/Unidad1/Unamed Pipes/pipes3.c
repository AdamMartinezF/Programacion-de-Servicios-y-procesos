#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <sys/wait.h>

int main() {
    int fd[2];
    pipe(fd);

    pid_t pid = fork();

    if (pid == 0) {
        // Proceso hijo: genera 2 aleatorios entre 1 y 50 y los envía por el pipe
        close(fd[0]);
        srand(getpid() ^ time(NULL));
        int num1 = rand() % 50 + 1;
        int num2 = rand() % 50 + 1;

        printf("Hijo (PID %d) genera: %d y %d\n", getpid(), num1, num2);
        write(fd[1], &num1, sizeof(int));
        write(fd[1], &num2, sizeof(int));

        close(fd[1]);
    } else {
        // Proceso padre: lee los 2 números y muestra suma, resta, multiplicación y división
        close(fd[1]);
        int num1, num2;

        read(fd[0], &num1, sizeof(int));
        read(fd[0], &num2, sizeof(int));

        printf("Padre (PID %d) recibe: %d y %d\n", getpid(), num1, num2);
        printf("Suma: %d\n", num1 + num2);
        printf("Resta: %d\n", num1 - num2);
        printf("Multiplicacion: %d\n", num1 * num2);
        if (num2 != 0) {
            printf("Division: %.2f\n", (float)num1 / num2);
        }

        close(fd[0]);
        wait(NULL);
    }
}
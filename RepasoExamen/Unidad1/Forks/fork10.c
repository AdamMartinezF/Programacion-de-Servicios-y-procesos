#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid, pid1;
    pid = fork();

    if (pid == 0) {
        int suma = 0;
        for (int i = 1; i <= 100; i++) {
            suma = suma + i;
        }
        printf("Mi PID es %d\n", getpid());
        printf("He calculado la suma de los numeros del 1 al 100 y es %d\n", suma);
    } else {
        pid1 = fork();
        if (pid1 == 0) {
            int suma2 = 0;
            for (int j = 101; j <= 200; j++) {
                suma2 = suma2 + j;
            }
            printf("Mi PID es %d\n", getpid());
            printf("He calculado la suma de los numeros del 101 al 200 y es %d\n", suma2);
        } else {
            wait(NULL);
            wait(NULL);
            printf("Todos los calculos han finalizado.\n");
        }
    }
}
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    // P1 define acumulado con su propio PID antes de crear hijos
    int acumulado = getpid();
    pid_t pid1, pid2, pid4, pid5;

    // P1 crea a P2
    pid1 = fork();

    if (pid1 == 0) {
        // P2 crea a P5
        pid5 = fork();

        if (pid5 == 0) {
            // Proceso P5
            pid_t miPid = getpid();
            if (miPid % 2 == 0) {
                printf("Soy P5 (PID %d, par) -> acumulado + 10 = %d\n", miPid, acumulado + 10);
            } else {
                printf("Soy P5 (PID %d, impar) -> acumulado - 100 = %d\n", miPid, acumulado - 100);
            }
        } else {
            // P2 espera a P5 y muestra su calculo
            wait(NULL);
            pid_t miPid = getpid();
            if (miPid % 2 == 0) {
                printf("Soy P2 (PID %d, par) -> acumulado + 10 = %d\n", miPid, acumulado + 10);
            } else {
                printf("Soy P2 (PID %d, impar) -> acumulado - 100 = %d\n", miPid, acumulado - 100);
            }
        }
    } else {
        // P1 crea a P3
        pid2 = fork();

        if (pid2 == 0) {
            // P3 crea a P4
            pid4 = fork();

            if (pid4 == 0) {
                // Proceso P4
                pid_t miPid = getpid();
                if (miPid % 2 == 0) {
                    printf("Soy P4 (PID %d, par) -> acumulado + 10 = %d\n", miPid, acumulado + 10);
                } else {
                    printf("Soy P4 (PID %d, impar) -> acumulado - 100 = %d\n", miPid, acumulado - 100);
                }
            } else {
                // P3 espera a P4 y muestra su calculo
                wait(NULL);
                pid_t miPid = getpid();
                if (miPid % 2 == 0) {
                    printf("Soy P3 (PID %d, par) -> acumulado + 10 = %d\n", miPid, acumulado + 10);
                } else {
                    printf("Soy P3 (PID %d, impar) -> acumulado - 100 = %d\n", miPid, acumulado - 100);
                }
            }
        } else {
            // P1 espera a sus dos hijos (P2 y P3)
            wait(NULL);
            wait(NULL);
            printf("Soy P1 (PID %d) -> acumulado inicial = %d\n", getpid(), acumulado);
        }
    }
}
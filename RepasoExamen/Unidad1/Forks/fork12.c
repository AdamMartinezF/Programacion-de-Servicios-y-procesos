#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid1, pid2, pid3;

    // P1 crea a P2
    pid1 = fork();

    if (pid1 == 0) {
        // Proceso P2
        pid_t miPid = getpid();
        pid_t miPadre = getppid();
        printf("Soy P2 -> Mi PID es %d, el PID de mi padre es %d y la suma es %d\n", miPid, miPadre, miPid + miPadre);
    } else {
        // P1 crea a P3
        pid2 = fork();

        if (pid2 == 0) {
            // Proceso P3 crea a P4
            pid3 = fork();

            if (pid3 == 0) {
                // Proceso P4
                pid_t miPid = getpid();
                pid_t miPadre = getppid();
                printf("Soy P4 -> Mi PID es %d, el PID de mi padre es %d y la suma es %d\n", miPid, miPadre, miPid + miPadre);
            } else {
                // P3 espera a su hijo P4
                wait(NULL);
                pid_t miPid = getpid();
                pid_t miPadre = getppid();
                printf("Soy P3 -> Mi PID es %d, el PID de mi padre es %d y la suma es %d\n", miPid, miPadre, miPid + miPadre);
            }
        } else {
            // P1 espera a sus dos hijos (P2 y P3)
            wait(NULL);
            wait(NULL);
            pid_t miPid = getpid();
            pid_t miPadre = getppid();
            printf("Soy P1 -> Mi PID es %d, el PID de mi padre es %d y la suma es %d\n", miPid, miPadre, miPid + miPadre);
        }
    }
}
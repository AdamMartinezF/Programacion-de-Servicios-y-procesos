#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    // Antes de que P1 haga fork(), su ppid es el abuelo de P2 y P3
    pid_t abueloDeP2YP3 = getppid();
    pid_t pid1, pid2;

    // P1 crea a P2
    pid1 = fork();

    if (pid1 == 0) {
        // Proceso P2
        printf("Soy P2 -> Mi PID es %d y el PID de mi abuelo es %d\n", getpid(), abueloDeP2YP3);
    } else {
        // P1 crea a P3
        pid2 = fork();

        if (pid2 == 0) {
            // En P3, su getppid() es el PID de P1 (que será el abuelo de P4, P5 y P6)
            pid_t abueloDeHijosP3 = getppid();
            pid_t p4, p5, p6;

            // P3 crea a P4
            p4 = fork();
            if (p4 == 0) {
                printf("Soy P4 -> Mi PID es %d y el PID de mi abuelo (P1) es %d\n", getpid(), abueloDeHijosP3);
            } else {
                // P3 crea a P5
                p5 = fork();
                if (p5 == 0) {
                    printf("Soy P5 -> Mi PID es %d y el PID de mi abuelo (P1) es %d\n", getpid(), abueloDeHijosP3);
                } else {
                    // P3 crea a P6
                    p6 = fork();
                    if (p6 == 0) {
                        printf("Soy P6 -> Mi PID es %d y el PID de mi abuelo (P1) es %d\n", getpid(), abueloDeHijosP3);
                    } else {
                        // P3 espera a sus 3 hijos (P4, P5 y P6)
                        wait(NULL);
                        wait(NULL);
                        wait(NULL);
                        printf("Soy P3 -> Mi PID es %d y no tengo abuelo en el arbol\n", getpid());
                    }
                }
            }
        } else {
            // P1 espera a sus 2 hijos (P2 y P3)
            wait(NULL);
            wait(NULL);
            printf("Soy P1 -> Mi PID es %d y no tengo abuelo en el arbol\n", getpid());
        }
    }
}
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid, pid2;
    pid = fork();

    if (pid == 0) {
        printf("Soy el proceso HIJO P2, mi PID es %d\n", getpid());
        printf("El PID de mi padre es %d\n", getppid());
        sleep(3);
    } else {
        pid2 = fork();
        if (pid2 == 0) {
            printf("Soy el proceso HIJO P3, mi PID es %d\n", getpid());
            printf("El PID de mi padre es %d\n", getppid());
            sleep(1);
        } else {
            printf("Soy el proceso PADRE P1, mi PID es %d\n", getpid());
            printf("El PID de mi padre es %d\n", getppid());
            wait(NULL);
            wait(NULL);
            printf("Todos mis hijos han terminado\n");
        }
    }
}
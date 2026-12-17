#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid, pid2;
    pid = fork();

    if (pid == 0) {
        //2
        sleep(10);
        printf("Despierto\n");
    } else {
        pid2 = fork();
        if (pid2 == 0) {
            //3
            printf("Soy el proceso HIJO P3, mi PID es %d\n", getpid());
            printf("El PID de mi padre es %d\n", getppid());
        } else {
            //1
            wait(NULL);
            wait(NULL);
            printf("Todos mis hijos han terminado\n");
        }
    }
}
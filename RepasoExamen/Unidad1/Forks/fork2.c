#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid = fork();

    if (pid == 0) {
        printf("Soy el proceso HIJO: Adam Martinez Fikri\n");
    } else {
        wait(NULL);
        printf("Soy el proceso PADRE\n");
        printf("Mi PID es: %d\n", getpid());
        printf("Mi hijo tenía el PID: %d\n", pid);
    }
}
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid1, pid2, pid3;

    pid1 = fork();
    if (pid1 == 0) {
        // P2
        if (getpid() % 2 == 0) {
            printf("P2 -> Mi pid es %d\n", getpid());
            printf("P2 -> El PID de mi padre es %d\n", getppid());
        } else {
            printf("P2 -> Mi pid es %d\n", getpid());
        }
    } else {
        pid2 = fork();
        if (pid2 == 0) {
            // P3
            pid3 = fork();
            if (pid3 == 0) {
                // P4
                if (getpid() % 2 == 0) {
                    printf("P4 -> Mi pid es %d\n", getpid());
                    printf("P4 -> El PID de mi padre es %d\n", getppid());
                } else {
                    printf("P4 -> Mi pid es %d\n", getpid());
                }
            } else {
                wait(NULL);
                if (getpid() % 2 == 0) {
                    printf("P3 -> Mi pid es %d\n", getpid());
                    printf("P3 -> El PID de mi padre es %d\n", getppid());
                } else {
                    printf("P3 -> Mi pid es %d\n", getpid());
                }
            }
        } else {
            // P1
            wait(NULL);
            wait(NULL);
            if (getpid() % 2 == 0) {
                printf("P1 -> Mi pid es %d\n", getpid());
                printf("P1 -> El PID de mi padre es %d\n", getppid());
            } else {
                printf("P1 -> Mi pid es %d\n", getpid());
            }
        }
    }
}
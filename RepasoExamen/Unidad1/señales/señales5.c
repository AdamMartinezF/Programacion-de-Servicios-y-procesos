#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

int pipe1[2];
pid_t pid2, pid3;

void handler_p2(int sig) {
    int num;
    read(pipe1[0], &num, sizeof(num));
    printf("P2 (par) lee: %d\n", num);
}

void handler_p3(int sig) {
    int num;
    read(pipe1[0], &num, sizeof(num));
    printf("P3 (impar) lee: %d\n", num);
}

int main() {
    pipe(pipe1);

    pid2 = fork();
    if (pid2 == 0) {
        close(pipe1[1]);
        signal(SIGUSR1, handler_p2);

        while (1) {
            pause();
        }
    }

    pid3 = fork();
    if (pid3 == 0) {
        close(pipe1[1]);
        signal(SIGUSR2, handler_p3);

        while (1) {
            pause();
        }
    }

    close(pipe1[0]);
    int num;

    while (1) {
        printf("Introduce un numero (0 para salir): ");
        scanf("%d", &num);
        write(pipe1[1], &num, sizeof(num));

        if (num == 0) {
            kill(pid2, SIGTERM);
            kill(pid3, SIGTERM);
            break;
        }

        if (num % 2 == 0) {
            kill(pid2, SIGUSR1);
        } else {
            kill(pid3, SIGUSR2);
        }

        usleep(100000);
    }

    close(pipe1[1]);
    wait(NULL);
    wait(NULL);
}
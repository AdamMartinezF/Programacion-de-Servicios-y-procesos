#include <stdio.h>
#include <unistd.h>
#include <signal.h>

int segundos = 0;

void fun_signal(int signum) {
    segundos = segundos + 5;
    printf("Han transcurrido %d segundos\n", segundos);
    alarm(5);
}

int main() {
    signal(SIGALRM, fun_signal);
    alarm(5);

    while (1) {
        pause();
    }
}
#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>

void fun_signal(int signum) {
    time_t hora;
    struct tm *info;
    char texto_hora[16];

    time(&hora);
    info = localtime(&hora);
    strftime(texto_hora, sizeof(texto_hora), "%H:%M:%S", info);

    FILE *f = fopen("salidas.txt", "a");
    fprintf(f, "Señal SIGINT recibida a las %s\n", texto_hora);
    fclose(f);
}

int main() {
    signal(SIGINT, fun_signal);

    while (1) {
        pause();
    }
}

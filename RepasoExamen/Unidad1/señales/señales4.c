#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>

int intervalo = 0;
int contador = 0;

void fun_signal(int signum) {
    time_t hora;
    struct tm *info;
    char texto_hora[16];

    time(&hora);
    info = localtime(&hora);
    strftime(texto_hora, sizeof(texto_hora), "%H:%M:%S", info);

    printf("Señal de alarma recibida a las %s\n", texto_hora);
    contador++;
    alarm(intervalo);
}

int main() {
    int veces;

    printf("¿Cuántas veces sonará la alarma?: ");
    scanf("%d", &veces);

    printf("¿Cada cuántos segundos se repetirá la alarma?: ");
    scanf("%d", &intervalo);

    printf("Alarma activada\n");

    signal(SIGALRM, fun_signal);
    alarm(intervalo);

    while (contador < veces) {
        pause();
    }

    alarm(0);
    printf("Alarma desactivada\n");
}
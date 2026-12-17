#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/wait.h>

int main() {
    int fd[2];
    pipe(fd);

    pid_t pid = fork();

    if (pid == 0) {
        // Proceso hijo: lee del pipe y muestra el resultado
        close(fd[1]);
        char buffer[128];
        ssize_t leidos = read(fd[0], buffer, sizeof(buffer) - 1);
        buffer[leidos] = '\0';
        printf("Soy el proceso hijo con pid %d\n", getpid());
        printf("Fecha/hora: %s", buffer);
        close(fd[0]);
    } else {
        // Proceso padre: obtiene fecha/hora y la escribe en el pipe
        close(fd[0]);
        time_t hora;
        time(&hora);
        char *fecha = ctime(&hora);
        write(fd[1], fecha, strlen(fecha) + 1);
        close(fd[1]);
        wait(NULL);
    }
}
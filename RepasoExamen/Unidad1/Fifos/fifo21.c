#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

int main() {
    // Descriptores de escritura y lectura, número aleatorio y factorial recibido
    int fd_w, fd_r, num, factorial;

    // Crea el fichero FIFO (named pipe) en /tmp con permisos de lectura y escritura
    mkfifo("/tmp/PIPE02", 0666);

    // Abre la FIFO para escritura y para lectura
    fd_w = open("/tmp/PIPE02", O_WRONLY);
    fd_r = open("/tmp/PIPE02", O_RDONLY);

    // Inicializa la semilla aleatoria, genera un número del 0 al 10 y lo escribe en la FIFO
    srand(time(NULL));
    num = rand() % 11;
    write(fd_w, &num, sizeof(num));

    // Lee el resultado calculado desde la FIFO y muestra el mensaje por pantalla
    read(fd_r, &factorial, sizeof(factorial));
    printf("El factorial de %d es: %d\n", num, factorial);

    // Cierra los descriptores y elimina la FIFO del sistema de ficheros
    close(fd_w);
    close(fd_r);
    unlink("/tmp/PIPE02");
}
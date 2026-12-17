#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <time.h>

int main() {
    // Descriptores de fichero de las dos FIFOs y variables para el número y su factorial
    int fd1, fd2, n, fact;

    // Crea las dos FIFOs (named pipes) en /tmp con permisos 0666
    mkfifo("/tmp/FIFO1", 0666);
    mkfifo("/tmp/FIFO2", 0666);

    // Abre FIFO1 en solo escritura y FIFO2 en solo lectura
    fd1 = open("/tmp/FIFO1", O_WRONLY);
    fd2 = open("/tmp/FIFO2", O_RDONLY);

    // Inicializa la semilla aleatoria, genera un número del 0 al 10 y lo escribe en FIFO1
    srand(time(NULL));
    n = rand() % 11;
    write(fd1, &n, sizeof(n));

    // Lee el factorial calculado desde FIFO2 y muestra el resultado por pantalla
    read(fd2, &fact, sizeof(fact));
    printf("%d! = %d\n", n, fact);

    // Elimina los ficheros FIFO del sistema de ficheros al terminar
    unlink("/tmp/FIFO1");
    unlink("/tmp/FIFO2");
}
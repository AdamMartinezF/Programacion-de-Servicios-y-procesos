#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

int main() {
    // Descriptores de fichero, número recibido y factorial inicializado a 1
    int fd1, fd2, n, fact = 1;

    // Abre FIFO1 en solo lectura y FIFO2 en solo escritura (en el orden inverso al programa 1)
    fd1 = open("/tmp/FIFO1", O_RDONLY);
    fd2 = open("/tmp/FIFO2", O_WRONLY);

    // Lee el número enviado por FIFO1
    read(fd1, &n, sizeof(n));

    // Calcula el factorial multiplicando desde 1 hasta n
    for (int i = 1; i <= n; i++) {
        fact = fact * i;
    }

    // Escribe el resultado calculado en FIFO2
    write(fd2, &fact, sizeof(fact));
}
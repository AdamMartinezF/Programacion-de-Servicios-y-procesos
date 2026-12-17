#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

int main() {
    // Descriptores de lectura y escritura, número leído y acumulador del factorial
    int fd_r, fd_w, num, factorial = 1;

    // Abre la FIFO en lectura y luego en escritura (en el orden inverso al programa 1)
    fd_r = open("/tmp/PIPE02", O_RDONLY);
    read(fd_r, &num, sizeof(num));
    close(fd_r);

    // Calcula el factorial multiplicando desde 1 hasta num
    for (int i = 1; i <= num; i++) {
        factorial = factorial * i;
    }

    // Abre la FIFO para escritura, envía el factorial calculado y cierra el descriptor
    fd_w = open("/tmp/PIPE02", O_WRONLY);
    write(fd_w, &factorial, sizeof(factorial));
    close(fd_w);
}
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

int main() {
    char *fifo1 = "FIFO1";
    char *fifo2 = "FIFO2";

    unlink(fifo1);
    unlink(fifo2);
    mkfifo(fifo1, 0666);
    mkfifo(fifo2, 0666);

    srand(time(NULL));
    int num = rand() % 11;

    int fd1 = open(fifo1, O_WRONLY);
    write(fd1, &num, sizeof(num));
    close(fd1);

    int fd2 = open(fifo2, O_RDONLY);
    int factorial;
    read(fd2, &factorial, sizeof(factorial));
    close(fd2);

    printf("El factorial de %d es: %d\n", num, factorial);

    unlink(fifo1);
    unlink(fifo2);
}
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

int main() {
    char *pipe02 = "PIPE02";

    unlink(pipe02);
    mkfifo(pipe02, 0666);

    srand(time(NULL));
    int num = rand() % 11;

    int fd_w = open(pipe02, O_WRONLY);
    write(fd_w, &num, sizeof(num));

    int fd_r = open(pipe02, O_RDONLY);
    int factorial;
    read(fd_r, &factorial, sizeof(factorial));

    printf("El factorial de %d es: %d\n", num, factorial);

    close(fd_w);
    close(fd_r);
    unlink(pipe02);
}
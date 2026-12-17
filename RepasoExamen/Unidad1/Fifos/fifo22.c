#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

int main() {
    char *pipe02 = "PIPE02";

    int fd_r = open(pipe02, O_RDONLY);
    int num;
    read(fd_r, &num, sizeof(num));
    close(fd_r);

    int factorial = 1;
    for (int i = 1; i <= num; i++) {
        factorial = factorial * i;
    }

    int fd_w = open(pipe02, O_WRONLY);
    write(fd_w, &factorial, sizeof(factorial));
    close(fd_w);
}
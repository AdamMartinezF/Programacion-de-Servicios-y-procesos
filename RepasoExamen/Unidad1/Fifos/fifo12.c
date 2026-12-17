#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

int main() {
    char *fifo1 = "FIFO1";
    char *fifo2 = "FIFO2";

    int fd1 = open(fifo1, O_RDONLY);
    int num;
    read(fd1, &num, sizeof(num));
    close(fd1);

    int factorial = 1;
    for (int i = 1; i <= num; i++) {
        factorial = factorial * i;
    }

    int fd2 = open(fifo2, O_WRONLY);
    write(fd2, &factorial, sizeof(factorial));
    close(fd2);
}
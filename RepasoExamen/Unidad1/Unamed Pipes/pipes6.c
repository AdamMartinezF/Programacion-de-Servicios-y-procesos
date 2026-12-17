#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid1, pid2;
    int fd1[2]; // P1 -> P2
    int fd2[2]; // P1 -> P3
    int fd3[2]; // P2 -> P1 (suma)
    int fd4[2]; // P3 -> P1 (multiplicacion)

    pipe(fd1);
    pipe(fd2);
    pipe(fd3);
    pipe(fd4);

    int num, num2, suma, multiplicacion;

    pid1 = fork();
    if (pid1 == 0) {
        // P2: lee dos numeros de fd1 y envia la suma por fd3
        close(fd1[1]);
        close(fd2[0]);
        close(fd2[1]);
        close(fd3[0]);
        close(fd4[0]);
        close(fd4[1]);

        read(fd1[0], &num, sizeof(num));
        read(fd1[0], &num2, sizeof(num2));

        suma = num + num2;
        write(fd3[1], &suma, sizeof(suma));

        close(fd1[0]);
        close(fd3[1]);
    } else {
        pid2 = fork();
        if (pid2 == 0) {
            // P3: lee dos numeros de fd2 y envia la multiplicacion por fd4
            close(fd1[0]);
            close(fd1[1]);
            close(fd2[1]);
            close(fd3[0]);
            close(fd3[1]);
            close(fd4[0]);

            read(fd2[0], &num, sizeof(num));
            read(fd2[0], &num2, sizeof(num2));

            multiplicacion = num * num2;
            write(fd4[1], &multiplicacion, sizeof(multiplicacion));

            close(fd2[0]);
            close(fd4[1]);
        } else {
            // P1: envia dos numeros a P2 y P3, y recibe suma y multiplicacion
            close(fd1[0]);
            close(fd2[0]);
            close(fd3[1]);
            close(fd4[1]);

            printf("Introduce un numero: ");
            scanf("%d", &num);
            printf("Introduce otro numero: ");
            scanf("%d", &num2);

            write(fd1[1], &num, sizeof(num));
            write(fd1[1], &num2, sizeof(num2));

            write(fd2[1], &num, sizeof(num));
            write(fd2[1], &num2, sizeof(num2));

            close(fd1[1]);
            close(fd2[1]);

            wait(NULL);
            wait(NULL);

            read(fd3[0], &suma, sizeof(suma));
            read(fd4[0], &multiplicacion, sizeof(multiplicacion));

            close(fd3[0]);
            close(fd4[0]);

            printf("La suma es %d y la multiplicacion es %d\n", suma, multiplicacion);
        }
    }
}
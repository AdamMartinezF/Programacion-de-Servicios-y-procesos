#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int fd1[2]; // Padre -> Hijo (numero)
    int fd2[2]; // Hijo  -> Padre (factorial)

    pipe(fd1);
    pipe(fd2);

    pid_t pid = fork();

    if (pid == 0) {
        // Proceso HIJO: lee el numero, calcula su factorial y lo devuelve
        close(fd1[1]);
        close(fd2[0]);

        int n;
        read(fd1[0], &n, sizeof(int));

        int factorial = 1;
        for (int i = 1; i <= n; i++) {
            factorial *= i;
        }

        printf("Hijo (PID %d) calcula %d! = %d\n", getpid(), n, factorial);
        write(fd2[1], &factorial, sizeof(int));

        close(fd1[0]);
        close(fd2[1]);
    } else {
        // Proceso PADRE: envia el numero, recibe el factorial y lo muestra
        close(fd1[0]);
        close(fd2[1]);

        int n;
        printf("Introduce un numero para calcular su factorial: ");
        scanf("%d", &n);

        write(fd1[1], &n, sizeof(int));

        int resultado;
        read(fd2[0], &resultado, sizeof(int));
        printf("Padre (PID %d) recibe que el factorial de %d es: %d\n", getpid(), n, resultado);

        close(fd1[1]);
        close(fd2[0]);
        wait(NULL);
    }
}
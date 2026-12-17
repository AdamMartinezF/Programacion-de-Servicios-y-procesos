#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int fd1[2]; // Padre -> Hijo (numero DNI)
    int fd2[2]; // Hijo  -> Padre (letra DNI)

    pipe(fd1);
    pipe(fd2);

    pid_t pid = fork();

    if (pid == 0) {
        // Proceso HIJO: lee el numero de DNI, calcula la letra y la envia por fd2
        close(fd1[1]);
        close(fd2[0]);

        int dni;
        read(fd1[0], &dni, sizeof(int));

        char letras[] = "TRWAGMYFPDXBNJZSQVHLCKE";
        char letra = letras[dni % 23];

        printf("Hijo (PID %d) calcula la letra para %d: %c\n", getpid(), dni, letra);
        write(fd2[1], &letra, sizeof(char));

        close(fd1[0]);
        close(fd2[1]);
    } else {
        // Proceso PADRE: pide el DNI, lo envia, recibe la letra y muestra el resultado
        close(fd1[0]);
        close(fd2[1]);

        int dni;
        printf("Introduce el numero del DNI: ");
        scanf("%d", &dni);

        write(fd1[1], &dni, sizeof(int));

        char letra;
        read(fd2[0], &letra, sizeof(char));
        printf("Padre (PID %d) -> DNI completo: %d-%c\n", getpid(), dni, letra);

        close(fd1[1]);
        close(fd2[0]);
        wait(NULL);
    }
}
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int pipe1[2]; // P2 -> P1 (media y maxima)
    int pipe2[2]; // P3 -> P1 (aprobados y suspensos)
    int pipe3[2]; // P1 -> P2 (10 notas)
    int pipe4[2]; // P1 -> P3 (10 notas)

    pipe(pipe1);
    pipe(pipe2);
    pipe(pipe3);
    pipe(pipe4);

    pid_t pid2, pid3;

    pid2 = fork();
    if (pid2 == 0) {
        // Proceso P2: lee 10 notas de pipe3[0], calcula media y maxima, y envia por pipe1[1]
        close(pipe1[0]);
        close(pipe2[0]);
        close(pipe2[1]);
        close(pipe3[1]);
        close(pipe4[0]);
        close(pipe4[1]);

        float notas[10];
        read(pipe3[0], notas, sizeof(notas));

        float suma = 0.0;
        float maxima = notas[0];
        for (int i = 0; i < 10; i++) {
            suma += notas[i];
            if (notas[i] > maxima) {
                maxima = notas[i];
            }
        }
        float media = suma / 10.0;

        write(pipe1[1], &media, sizeof(media));
        write(pipe1[1], &maxima, sizeof(maxima));

        close(pipe3[0]);
        close(pipe1[1]);
    } else {
        pid3 = fork();
        if (pid3 == 0) {
            // Proceso P3: lee 10 notas de pipe4[0], cuenta aprobados y suspensos, y envia por pipe2[1]
            close(pipe1[0]);
            close(pipe1[1]);
            close(pipe2[0]);
            close(pipe3[0]);
            close(pipe3[1]);
            close(pipe4[1]);

            float notas[10];
            read(pipe4[0], notas, sizeof(notas));

            int aprobados = 0;
            int suspensos = 0;
            for (int i = 0; i < 10; i++) {
                if (notas[i] >= 5.0) {
                    aprobados++;
                } else {
                    suspensos++;
                }
            }

            write(pipe2[1], &aprobados, sizeof(aprobados));
            write(pipe2[1], &suspensos, sizeof(suspensos));

            close(pipe4[0]);
            close(pipe2[1]);
        } else {
            // Proceso P1: pide 10 notas, las envia a P2 y P3, y muestra los resultados recibidos
            close(pipe1[1]);
            close(pipe2[1]);
            close(pipe3[0]);
            close(pipe4[0]);

            float notas[10];
            for (int i = 0; i < 10; i++) {
                do {
                    printf("Introduce la nota del alumno %d (0 a 10): ", i + 1);
                    scanf("%f", &notas[i]);
                } while (notas[i] < 0.0 || notas[i] > 10.0);
            }

            write(pipe3[1], notas, sizeof(notas));
            write(pipe4[1], notas, sizeof(notas));

            close(pipe3[1]);
            close(pipe4[1]);

            wait(NULL);
            wait(NULL);

            float media, maxima;
            int aprobados, suspensos;

            read(pipe1[0], &media, sizeof(media));
            read(pipe1[0], &maxima, sizeof(maxima));
            read(pipe2[0], &aprobados, sizeof(aprobados));
            read(pipe2[0], &suspensos, sizeof(suspensos));

            close(pipe1[0]);
            close(pipe2[0]);

            printf("\n--- Resultados en P1 ---\n");
            printf("Nota media: %.2f\n", media);
            printf("Nota maxima: %.2f\n", maxima);
            printf("Aprobados (>= 5): %d\n", aprobados);
            printf("Suspensos (< 5): %d\n", suspensos);
        }
    }
}
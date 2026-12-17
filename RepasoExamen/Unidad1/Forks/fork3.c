#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
int main(){
    printf("Inicio\n");
pid_t pid = fork();
printf("Después del fork\n");
if (pid == 0) {
 printf("Soy el hijo\n");
} else {
 printf("Soy el padre\n");
}
printf("Fin\n");
}
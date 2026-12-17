#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
int main(){
    pid_t pid1,pid2,pid3;
    pid1 = fork();
    if(pid1 == 0){
        //primer Hijo
        printf("P2 EMPIEZA"\n);
        sleep(5);
        printf("P2 TERMINA"\n);
    }else{
        pid2 = fork();
        if(pid2 == 0){
            printf("P3 EMPIEZA"\n);
            sleep(2);
            printf("P3 termina"\n);
        }else{
            pid3 = fork();
            if(pid3 == 0){
                printf("P4 EMPIEZA"\n);
                sleep(4);
                printf("P4 termina"\n);
            }
            wait(NULL);
            wait(NULL);
            wait(NULL);
            printf("Mis hijos han terminado." \n);
        }
    }
}
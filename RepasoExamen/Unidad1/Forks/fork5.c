#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(){
    pid_t pid, pid2;
    pid = fork();
    if(pid == 0){
        //proceso P2
        pid2 = fork();
        if(pid2 == 0){
            //proceso P3
            printf("Soy el proceso P3, mi PID es %d\n",getpid());
            printf("El PID de mi padre es %d\n", getppid());
        }else{
            wait(NULL);
            printf("Soy el proceso P2, mi PID es %d\n",getpid());
            printf("El PID de mi padre es %d\n", getppid());
        }
    }else{
        //proceso P1
        wait(NULL);
        printf("Soy el proceso P1, mi PID es %d\n",getpid());
        printf("El PID de mi hijo es %d\n", pid);
    }
}
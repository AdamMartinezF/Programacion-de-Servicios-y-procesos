#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
void main()
{
printf("CCC \n");
//pid_t pid = fork();
if (fork () != 0)
{
    wait(NULL);
    printf("AAA \n");
} else {
    printf("BBB \n");
}
}
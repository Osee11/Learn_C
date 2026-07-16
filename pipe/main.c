#include <unistd.h>
#include <stdio.h>
#include <sys/wait.h>

int main(){
    int fd[2];
    pipe(fd);
    int pid1 = fork();
    if(pid1 == 0){
        close(fd[0]);
        dup2(fd[1],1);
        close(fd[1]);
        char *arg[] = {"ls",NULL};
        execvp("ls",arg);
    }
    int pid2 = fork();
    if(pid2 == 0){
        close(fd[1]);
        dup2(fd[0],0);
        close(fd[0]);
        char *arg[] = {"grep",".c",NULL};
        execvp("grep",arg);
    }
    close(fd[0]);
    close(fd[1]);
    wait(NULL);
    wait(NULL);
}
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(){
    int fd[2];
    pipe(fd);
    int pid1 = fork();
    if(pid1 == 0){
        close(fd[0]);
        dup2(fd[1],1);
        close(fd[1]);
        char *arg[] = {"ls","-la",NULL};
        execvp("ls",arg);
        perror("execvp ls");
        _exit(1);
    }
    int pid2 = fork();
    if(pid2 == 0){
        //close(fd[1]);
        dup2(fd[0],0);
        close(fd[0]);
        char *argc[] = {"grep","main",NULL};
        execvp("grep",argc);
        perror("execvp grep");
        _exit(1);
    }

    close(fd[0]);
    close(fd[1]);
    wait(NULL);
    wait(NULL);
}
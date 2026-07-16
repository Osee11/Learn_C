#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <signal.h>

void handle(){
    printf("\nInterruption\n");
}

int main(){
    signal(SIGINT,handle);
    while(1){
    int statut = 1;
    char input[100] = {0};
    char *arg[20];
    int i = 0;

    printf("Entrez une cmd shell\n");
    fgets(input,sizeof(input),stdin);
    input[strcspn(input,"\n")] = '\0';

    char *Token = strtok(input," ");
    while(Token != NULL && i < 19){
        arg[i++] = Token;
        Token = strtok(NULL," ");
    }
    arg[i] = NULL;
    if(arg[0] == NULL){
        continue;
    }
    if(strcmp("exit",arg[0]) == 0){
        break;
    }
    int pid = fork();
    if(pid == 0){
        signal(SIGINT,SIG_DFL);
        execvp(arg[0],arg);
        perror("Erreur");
        _exit(statut);
    }
    if(pid > 0){
        wait(&statut);
    }
}
}
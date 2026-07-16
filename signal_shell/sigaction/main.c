#define _POSIX_C_SOURCE 200809L // pour permettre a vscode de ne plus afficher :struct sigaction sa;en rouge
#include <signal.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>


void handle(){
    printf("\nInterruption\n");
}


int main(){
    struct sigaction sa;
    sa.sa_handler = handle;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);
    
    while(1){
    char input[100] = {0};
    int statut = 1;
    char *arg[20];
    int i = 0;

    printf("$ ");
    fgets(input,sizeof(input),stdin);
    input[strcspn(input,"\n")] = '\0';

    char *token = strtok(input," ");
    while(token != NULL && i < 19){
        arg[i++] = token;
        token = strtok(NULL," ");
    }
    arg[i] = NULL;
    if(arg[0] == NULL)continue;
    if(strcmp("exit",arg[0]) == 0)break;
    int pid = fork();
    if(pid == 0){
        execvp(arg[0],arg);
        perror("Erreur");
        _exit(statut);
    }
    wait(&statut);
}
}
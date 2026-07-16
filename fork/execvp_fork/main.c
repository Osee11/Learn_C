#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

int main(){
    
    printf("Processus source\n");
    while(1){
        char input[120] = {0};
    char *arg[10];
    int i = 0;

    printf("Entrez une commande shell\n");
    fgets(input,sizeof(input),stdin);

    input[strcspn(input,"\n")] = '\0';

    char *tok = strtok(input," ");
    while(tok != NULL && i < 9){
        arg[i++] = tok;
        tok = strtok(NULL," ");
    }
    arg[i] = NULL;
    if(arg[0] == NULL) continue;
    if(strcmp("exit",arg[0]) == 0){
        break;
    }
    //if(strcmp("clear",arg[0]) == 0)
    int pid = fork();
    int statut = 1;
    if(pid == 0){
        execvp(arg[0],arg);
        perror("Une erreur s'est produite");
        _exit(statut);
    }
    wait(&statut);
    if(WIFEXITED(statut)){
        printf("Terminee avec un exit code %d\n",WEXITSTATUS(statut));
    }else if(WIFSIGNALED(statut)){
        printf("Terminee avec une interruption %d\n",WTERMSIG(statut));
    }
    }
}
    

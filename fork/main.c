#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

/*
WIFEXITED(status)    // le fils a terminé normalement ?
WEXITSTATUS(status)  // si oui, quel code de sortie ?
WIFSIGNALED(status)  // le fils a été tué par un signal ?
WTERMSIG(status)     // si oui, quel signal ?
*/

int main(){
    printf("Affichage parent\n");
    int pid;
    pid = fork();
     if(pid > 0){
        printf("Je suis le processus parent avec pid enfant %d\n",pid);
        printf("Je suis le processus parent avec un pid personnelle %d\n",getpid());
        printf("Je suis le processus parent avec un pid parent %d\n",getppid());
        int status;
        wait(&status);

        //Implementation Macro pour resultat wait(&status)
        if(WIFEXITED(status)){
            printf("Le fils a terminee normalement avec un code %d\n",WEXITSTATUS(status));
        }else if(WIFSIGNALED(status)){
            printf("Le fils a ete stoppee par un signal %d\n",WTERMSIG(status));
        }
        
        printf("statut: %d\n",status);//Un simple printf de statut est inutile et illisible
    }else if(pid == 0){
        printf("Je suis le processus enfant avec un pid renvoyee par fork pour enfant %d\n",pid);
        printf("Je suis le processus enfant avec un pid personnelle %d\n",getpid());
        printf("Je suis le processus enfant avec un pid parent %d\n",getppid());
        sleep(2);
        printf("\nGetppid apres un sleep(2) %d\n",getppid());
        _exit(42);
        
    }
    else{
        printf("Erreur PID");
    }
}
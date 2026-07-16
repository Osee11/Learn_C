#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

int main(){
    int pid = fork();
    int statut;
    if(pid > 0){
        printf("Processus parent\nPID perso: %d\nLancement de la cmd ls avec un processus enfant...\n",getpid());
        
        wait(&statut);
        if(WIFEXITED(statut)){
            printf("Processus enfant a termine sans probleme avec un exit %d\n",WEXITSTATUS(statut));
        }else if (WIFSIGNALED(statut)){
            printf("Processus terminee avec un signal_killer %d\n",WTERMSIG(statut));
        }
    }else if (pid == 0){
        printf("Processus enfant\nPID perso: %d\nLancement de ls\n",getpid());
        execl("/bin/l","ls","-la",NULL);
        perror("Une erreur s'est produite");//ça ne marche pas apres un execl
        sleep(2);
        _exit(statut);
    }
}
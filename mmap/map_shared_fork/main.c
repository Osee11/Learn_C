#define _GNU_SOURCE
#include <stdio.h>
#include <sys/mman.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <wait.h>
int main(){
    int *ecrire = mmap(NULL,sizeof(int),PROT_READ | PROT_WRITE,MAP_SHARED | MAP_ANONYMOUS,-1,0);
    if(ecrire == MAP_FAILED){
        printf("Erreur ecriture mmap\n");
        return -1;
    }
    int pid = fork();
    if(pid == 0){
        printf("Processus enfant\nDonner la valeur 42 a la variable ecrire\n");
        *ecrire = 42;
        printf("Fin");
        fflush(stdout);
    }else if(pid > 0){
    wait(NULL);
    printf("\nProcessus parent a pris le controle\nAffichage de la valeur ecrite par le processus enfant\n");
    printf("Valeur = %d\n",*ecrire);
    }
}
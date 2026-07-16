#include "ecrire.h"

int main(){
    ecrire("Bonjour Osee","hello");
    lire("hello");
    printf("\nDelete ? [Y/n]\n");
    char choix[10];
    scanf("%s",choix);
    if(strcmp("Y",choix) == 0){
        supprimer("hello");
        return 0;
    }else if(strcmp("n",choix) == 0){
        return 0;
    }else{
        printf("Choix incorrect\n");
        return 0;
    }
}
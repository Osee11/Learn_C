#include <stdio.h>
#include <stdlib.h>

void ecrire_fichier(const char *nom) { 
    /* TODO */
    FILE *f = fopen(nom,"w");
    if(f == NULL){
        printf("Impossible d'ecrire dans ce fichier\n");
        return;
    }
    fprintf(f,"Hello Dear\nHow are you ?\n");
    fclose(f);
 }
void lire_fichier(const char *nom)   { 
    /* TODO */
    FILE *f = fopen(nom,"r");
    if(f == NULL){
        printf("Impossible de lire ce fichier\n");
        return;
    }
    char ligne[100];
    while(fgets(ligne,sizeof(ligne),f) != NULL){
        printf("%s",ligne);
    }
    fclose(f);
 }

int main() {
    ecrire_fichier("data.txt");
    lire_fichier("data.txt");
    return 0;
}
#include "ecrire.h"

void ecrire(char content[200],char *nomFichier){
    char nom[50];
    snprintf(nom,sizeof(nom),"%s.txt",nomFichier);
    FILE *f = fopen(nom,"w");
    if (f == NULL)
    {
        return;
    }
    fprintf(f,"%s",content);
    fclose(f);
    
}
void lire(char *nomFichier){
    char nom[50];
    snprintf(nom,sizeof(nom),"%s.txt",nomFichier);
    FILE *f = fopen(nom,"r");
    if(f == NULL)return;
    char ligne[100];
    printf("Lecture en cours\n");
    while(fgets(ligne,sizeof(ligne),f) != NULL){
        printf("%s\n",ligne);
    }
    printf("Fin\n");
    fclose(f);
}
void supprimer(char *nomFichier){
    char mot[50];
    snprintf(mot,sizeof(mot),"%s.txt",nomFichier);
    remove(mot);
}
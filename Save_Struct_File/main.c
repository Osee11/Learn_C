#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char nom[50];
    int age;
    float note;
} Etudiant;

// Sauvegarder un tableau d'étudiants
void sauvegarder(const char *nom_fichier, Etudiant tab[], int taille) {
    /* TODO */
    FILE *f = fopen(nom_fichier,"w");
    if(f == NULL){
        printf("Impossible d'ecrire dans ce fichier\n");
        return;
    }
    int  i = 0;
    while(i < taille){
        fprintf(f,"%s | %i |%f \n",tab[i].nom,tab[i].age,tab[i].note);
        i++;
    }
    printf("=== Sauvegarde reussi ===\n");
    fclose(f);
    return;
}

// Charger les étudiants depuis le fichier
void charger(const char *nom_fichier) {
    /* TODO */
    FILE *f = fopen(nom_fichier,"r");
    if(f == NULL){
        printf("Impossible de lire ce fichier\n");
        return;
    }
    char ligne[100];
    Etudiant temp;
    char nom[50];
    int age;
    float note;

    while(fgets(ligne,sizeof(ligne),f) != NULL){
        sscanf(ligne,"%s |%i |%f",nom,&age,&note);
        strcpy(temp.nom,nom);
        temp.age = age;
        temp.note = note;
        printf("NOM: %s\nAge: %i\nNOTE:%f\n\n",temp.nom,temp.age,temp.note);
    }
    printf(" ===FIN=== \n");
}

int main() {
    Etudiant etudiants[] = {
        {"Osée",21,17.5},
        {"Precieux",22, 15.0},
        {"Marie",20,18.0},
        {"Jeanne",23,12.5}
    };
    int taille = sizeof(etudiants) / sizeof(etudiants[0]);

    printf("=== Sauvegarde ===\n");
    sauvegarder("etudiants.txt", etudiants, taille);

    printf("=== Chargement ===\n");
    charger("etudiants.txt");

    return 0;
}
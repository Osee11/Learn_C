#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char nom[50];
    int age;
    float note;
} Etudiant;

void sauvegarder_binaire(const char *nom_fichier, Etudiant tab[], int taille) {
    /* TODO */
    FILE *f = fopen(nom_fichier,"wb");
    if(f == NULL){
        printf("Impossible d'ecrire dans ce fichier\n");
        return;
    }
    int i = 0;
    while(i<taille){
        fwrite(&tab[i],sizeof(Etudiant),1,f);
        i++;
    }
    printf("Sauvegarde reussi\n");
    fclose(f);
}

void charger_binaire(const char *nom_fichier) {
    /* TODO */
    FILE *f = fopen(nom_fichier,"rb");
    if(f == NULL){
        printf("Impossible de lire ce fichier\n");
        return;
    }
    Etudiant temp;
    char ligne[100];
    //while(fgets(ligne,sizeof(ligne),f) != NULL){
        
    while(fread(&temp,sizeof(Etudiant),1,f)){
        printf("Nom: %s\nAge: %i\nNote: %f\n",temp.nom,temp.age,temp.note);
    }
    fclose(f);
}

int main() {
    Etudiant etudiants[] = {
        {"Osée",     21, 17.5},
        {"Precieux", 22, 15.0},
        {"Marie",    20, 18.0},
        {"Jeanne",   23, 12.5}
    };
    int taille = sizeof(etudiants) / sizeof(etudiants[0]);

    printf("=== Sauvegarde binaire ===\n");
    sauvegarder_binaire("etudiants.bin", etudiants, taille);

    printf("=== Chargement binaire ===\n");
    charger_binaire("etudiants.bin");

    return 0;
}
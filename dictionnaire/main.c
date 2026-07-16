#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct Noeud {
    char mot[50];
    char definition[200];
    struct Noeud *gauche;
    struct Noeud *droit;
} Noeud;

// Créer un nœud
Noeud *creer_noeud(const char *mot, const char *definition) {
    Noeud *nouveau = malloc(sizeof(Noeud));
    if(nouveau == NULL){
        return NULL;
    }
    strcpy(nouveau->mot,mot);
    strcpy(nouveau->definition,definition);
    nouveau->gauche = NULL;
    nouveau->droit = NULL;
    return nouveau;
}

// Insérer un mot (ordre alphabétique avec strcmp)
Noeud *inserer(Noeud *racine, const char *mot, const char *definition) {
    /* TODO */
    if(racine == NULL){
        racine = creer_noeud(mot,definition);
        return racine;
    }else{
            Noeud *noeud = racine;
            Noeud *prev;

            while(1){
                if(strcmp(noeud->mot,mot) == 0){
                    return racine;
                }else if(strcmp(noeud->mot,mot) < 0){
                    prev = noeud;
                    noeud = noeud->droit;
                }else{
                    prev = noeud;
                    noeud = noeud->gauche;
                }
                if(noeud == NULL) break;
            }
            noeud = creer_noeud(mot,definition);
            if(strcmp(prev->mot,mot) < 0){
                prev->droit = noeud;
            }else{
                prev->gauche = noeud;
            }
            return racine;
        }
    }


// Rechercher un mot → retourne le nœud ou NULL
Noeud *rechercher(Noeud *racine, const char *mot) {
    /* TODO */
    if(racine == NULL){
        return NULL;
    }else{
        Noeud *noeud = racine;
        while(1){
            if(strcmp(noeud->mot,mot) == 0){
                return noeud;
            }else if(strcmp(noeud->mot,mot) > 0){
                noeud = noeud->gauche;
            }else{
                noeud = noeud->droit;
            }
            if(noeud == NULL){
                return NULL;
            }
        }
        return noeud;
    }
}

// Afficher tout le dictionnaire (infixe = trié !)
void afficher(Noeud *racine) {
    /* TODO */
    if(racine == NULL) return;

    afficher(racine->gauche);
    printf("%s -> %s\n",racine->mot,racine->definition);
    afficher(racine->droit);
}

// Libérer la mémoire
void liberer(Noeud *racine) {
    /* TODO */
    if(racine == NULL) return;
    liberer(racine->gauche);
    liberer(racine->droit);
    free(racine);
}

int main() {
    Noeud *dico = NULL;

    dico = inserer(dico, "chat",    "Animal domestique qui miaule");
    dico = inserer(dico, "arbre",   "Plante avec un tronc et des branches");
    dico = inserer(dico, "voiture", "Véhicule à 4 roues");
    dico = inserer(dico, "zebre",   "Animal rayé noir et blanc");
    dico = inserer(dico, "banane",  "Fruit jaune");

    printf("=== Dictionnaire complet ===\n");
    afficher(dico);

    printf("\n=== Recherche ===\n");
    Noeud *res = rechercher(dico, "chat");
    if(res) printf("%s : %s\n", res->mot, res->definition);
    else    printf("Mot non trouvé\n");

    res = rechercher(dico, "lion");
    if(res) printf("%s : %s\n", res->mot, res->definition);
    else    printf("lion : Non trouvé\n");

    liberer(dico);
    return 0;
}
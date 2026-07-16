#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ARBRE_VIDE false

typedef struct Noeud {
    int data;
    struct Noeud *gauche;
    struct Noeud *droit;
} Noeud;


// Créer un nouveau nœud
Noeud *creer_noeud(int valeur) { /* TODO */ 
    Noeud *noeud = malloc(sizeof(Noeud));
    if(noeud == NULL){
        printf("Erreur\n");
        return NULL;
    }
    noeud->data = valeur;
    noeud->gauche = NULL;
    noeud->droit = NULL;
    return noeud;
}


// Insérer une valeur dans le BST
Noeud *inserer(Noeud *racine, int valeur) { /* TODO */ 
    
    if(racine == NULL){
        racine = creer_noeud(valeur);
        return racine;
    }else{
            Noeud *creer = creer_noeud(valeur);
            Noeud *noeud = racine;
        while(1){
            if(noeud->data > valeur && noeud->gauche != NULL){
                noeud = noeud->gauche;
            }else if(noeud->data < valeur && noeud->droit != NULL){
                noeud = noeud->droit;
            }else if(noeud->data > valeur && noeud->gauche == NULL){
                noeud->gauche = creer;
                break;
            }else if(noeud->data < valeur && noeud->droit ==  NULL){
                noeud->droit = creer;
                break;
            }else if(noeud->data == valeur){
                break;
            }
        }
        return racine;
        
    }
}

// Rechercher une valeur
bool rechercher(Noeud *racine, int valeur) { /* TODO */ 
    if(racine == NULL){
        printf("Arbre vide\n");
        return ARBRE_VIDE;
    }else{
        Noeud *noeud = racine;
        while(1){
            if(noeud->data == valeur){
                return true;
            }else{
                if(valeur < noeud->data){
                    if(noeud->gauche != NULL){
                        noeud = noeud->gauche;
                    }else{
                        return false;
                    }
                }else{
                    if(noeud->droit != NULL){
                        noeud = noeud->droit;
                    }else{
                        return false;
                    }
                }
            }
        }
    }
}

// Parcours infixe (gauche → racine → droit)
void infixe(Noeud *racine) { /* TODO */ 
    if(racine == NULL){
        return;
    }
    infixe(racine->gauche);
    printf("%d ",racine->data);
    infixe(racine->droit);

}

/*
 Parcours préfixe (racine → gauche → droit)
*/
void prefixe(Noeud *racine) { 
    if(racine == NULL){
        return;
    }
    printf("%d ",racine->data);
    prefixe(racine->gauche);
    prefixe(racine->droit);
}

// Parcours postfixe (gauche → droit → racine)
void postfixe(Noeud *racine) { 
    if(racine == NULL){
        return;
    }
    postfixe(racine->gauche);
    postfixe(racine->droit);
    printf("%d ",racine->data);
}

// Libérer toute la mémoire
void liberer(Noeud *racine) { 
     /* TODO */
     if(racine == NULL){
        return;
     }else{
        liberer(racine->gauche);
        liberer(racine->droit);
        free(racine);
     }
     
}

int main() {
    Noeud *racine = NULL;

    racine = inserer(racine, 10);
    racine = inserer(racine, 5);
    racine = inserer(racine, 15);
    racine = inserer(racine, 3);
    racine = inserer(racine, 7);
    racine = inserer(racine, 12);
    racine = inserer(racine, 20);

    printf("Infixe   : "); infixe(racine);   printf("\n");
    printf("Préfixe  : "); prefixe(racine);  printf("\n");
    printf("Postfixe : "); postfixe(racine); printf("\n");

    printf("Recherche 7  : %s\n", rechercher(racine, 7)  ? "Trouvé" : "Non trouvé");
    printf("Recherche 99 : %s\n", rechercher(racine, 99) ? "Trouvé" : "Non trouvé");

    liberer(racine);
    return 0;
}
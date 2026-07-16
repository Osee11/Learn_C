#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Tableau dynamique qui grandit automatiquement
typedef struct {
    int *data;
    int taille;
    int capacite;
} TabDynamique;

// Initialiser
void init(TabDynamique *t) { 
    /* TODO */
    t->taille = 0;
    t->capacite = 1;
    t->data = malloc(t->capacite * sizeof(int));
    if(t->data == NULL){
        t->capacite = 0;
        return;
    }
    
 }

// Ajouter un élément (agrandir si nécessaire)
void ajouter(TabDynamique *t, int valeur) { 
    /* TODO */
    if(t->taille == t->capacite){
        t->capacite*=2;
        t->data = realloc(t->data,t->capacite * sizeof(int));
        if(t->data == NULL){
            t->capacite = 0;
            t->taille = 0;
            return;
        }
    }
        t->data[t->taille] = valeur;
        t->taille++;
}

// Afficher
void afficher(TabDynamique *t){ 
    /* TODO */
        for(int i = 0;i < t->taille;i++){
        printf("%d\n",t->data[i]);
    }
    
 }

// Libérer
void liberer(TabDynamique *t) { 
    /* TODO */
    if(t == NULL)return;
    free(t->data);
    t->data = NULL;
    t->capacite = 0;
    t->taille = 0;

 }

int main() {
    TabDynamique t;
    init(&t);

    for(int i = 1; i <= 10; i++)
        ajouter(&t, i * 10);

    afficher(&t);
    liberer(&t);
    return 0;
}
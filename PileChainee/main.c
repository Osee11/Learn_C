#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define VIDE -1

// ── Structures ──────────────────────────────────────────
typedef struct Noeud {
    int data;
    struct Noeud *suivant;
} Noeud;

typedef struct {
    Noeud *sommet;
    int taille;
} Pile;

// ── Fonctions ───────────────────────────────────────────

void init_pile(Pile *p) {
    // TODO
    p->taille = 0;
    p->sommet = NULL;
}

bool est_vide(Pile *p) {
    // TODO
    if(p->taille == 0){
        return true;
    }else{
        return false;
    }
}

void empiler(Pile *p, int valeur) {
    // TODO : malloc un nœud, le mettre en tête
    if(p != NULL ){
        Noeud *n = malloc(sizeof(Noeud));
        if(n == NULL){
            printf("Erreur d'allocation memoire\n");
            return;
        }

        if(est_vide(p)){
            n->data = valeur;
            n->suivant = NULL;
            p->taille++;
            p->sommet = n;
        }else{
            n->data = valeur;
            n->suivant = p->sommet;
            p->taille++;
            p->sommet = n;
        }
        
            
           
    }
}

int depiler(Pile *p) {
    // TODO : supprimer la tête, free, retourner la valeur
    if(est_vide(p)){
        return VIDE;
    }else{
        int data = p->sommet->data;
        Noeud *nouveau = p->sommet->suivant;
        free(p->sommet);
        p->taille--;
        p->sommet = nouveau;
        return data;
    }
}

int sommet_pile(Pile *p) {
    // TODO : retourner la valeur du sommet SANS supprimer
    if(est_vide(p)){
        return VIDE;
    }else{
        return p->sommet->data;
    }
}

void afficher_pile(Pile *p) {
    // TODO : afficher du sommet vers le bas
    for(Noeud *n = p->sommet; n != NULL ; n = n->suivant){
        if(n == p->sommet){
            printf("top %d\n",n->data);
        }else if (n->suivant == NULL){
            printf("    %d bottom\n",n->data);
        }else{
            printf("    %d\n",n->data);
        }
    }
}

void vider_pile(Pile *p) {
    // TODO : free tous les nœuds
    Noeud *noeud = p->sommet;
    while(noeud != NULL){
        Noeud *next = noeud->suivant;
        free(noeud);
        noeud = next;
    }
    p->sommet = NULL;
    p->taille = 0;
    return;
}

// ── Main ────────────────────────────────────────────────
int main() {
    Pile p;
    init_pile(&p);

    empiler(&p, 10);
    empiler(&p, 20);
    empiler(&p, 30);

    afficher_pile(&p);  // 30 → 20 → 10

    printf("Sommet : %d\n", sommet_pile(&p));  // 30
    printf("Dépilé : %d\n", depiler(&p));       // 30

    afficher_pile(&p);  // 20 → 10

    vider_pile(&p);
    printf("Vide ? %s\n", est_vide(&p) ? "Oui" : "Non");  // Oui

    return 0;
}
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define VIDE -1

typedef struct Noeud {
    int data;
    struct Noeud *suivant;
} Noeud;

typedef struct {
    Noeud *avant;
    Noeud *arriere;
    int taille;
} File;

void init_file(File *f) { /* TODO */ 
    if(f == NULL){
        printf("Erreur\n");
        return;
    }else{
        f->avant = NULL;
        f->arriere = NULL;
        f->taille = 0;
    }
    return;
}

bool est_vide(File *f) { /* TODO */ 
    if(f == NULL){
        printf("Erreur\n");
        return false;
    }
    if(f->taille == 0){
        return true;
    }else{
        return false;
    }
}

void enfiler(File *f, int valeur) { /* TODO : ajouter par l'arrière */ 
    if(f == NULL){
        printf("Erreur\n");
        return;
    }else{
        Noeud *nouveau = malloc(sizeof(Noeud));
        if(nouveau == NULL){printf("Erreur\n"); return;}
            nouveau->data = valeur;
            nouveau->suivant = NULL;
        if(est_vide(f)){
            f->avant = nouveau;
            f->arriere = nouveau;
        }else{
            f->arriere->suivant = nouveau;
            f->arriere = nouveau;
        }
        f->taille++;
    }
}

int defiler(File *f) { /* TODO : retirer par l'avant */ 
    if(f == NULL){
        printf("Erreur\n");
        return VIDE;
    }else{
        if(est_vide(f)){
            printf("File vide\n");
            return VIDE;
        }else{
            int valeur = f->avant->data;
            Noeud *del = f->avant;
            f->avant = f->avant->suivant;
            f->taille--;
            free(del);
            if(est_vide(f)){
                f->arriere = NULL;
            }
            return valeur;
        }
    }
}

int avant_file(File *f) { /* TODO : lire l'avant sans retirer */ 
    if(f == NULL){
        printf("Erreur\n");
        return VIDE;
    }else{
        if(est_vide(f)){
            printf("File vide\n");
            return VIDE;
        }else{
            return f->avant->data;
        }
    }
}

void afficher_file(File *f) { /* TODO */ 
    if(f == NULL){
        printf("Erreur\n");
        return;
    }else{
        if(est_vide(f)){
            printf("File vide\nRien à afficher\n");
            return;
        }else{
            for(Noeud *n = f->avant;n != NULL; n = n->suivant){
                if(n == f->avant){
                    printf("Tête %d\n",n->data);
                }else if(n->suivant == NULL){
                    printf("     %d Queue\n",n->data);
                }else{
                    printf("     %d\n",n->data);
                }
            }
        }
    }
}

void vider_file(File *f) { /* TODO */ 
    if(f == NULL){
        printf("Erreur\n");
        return;
    }else{
        if(est_vide(f)){
            printf("File deja vide\n");
            return;
        }else{
            Noeud *noeud = f->avant;
            Noeud  *next;
            while (noeud != NULL)
            {
                next = noeud->suivant;
                free(noeud);
                noeud = next;
            }
            f->avant = NULL;
            f->arriere = NULL;
            f->taille = 0;
        }
    }
}

int main() {
    File f;
    init_file(&f);

    enfiler(&f, 10);
    enfiler(&f, 20);
    enfiler(&f, 30);

    afficher_file(&f);  // avant: 10 → 20 → 30 :arriere

    printf("Avant : %d\n", avant_file(&f));  // 10
    printf("Défilé : %d\n", defiler(&f));     // 10

    afficher_file(&f);  // avant: 20 → 30 :arriere

    vider_file(&f);
    printf("Vide ? %s\n", est_vide(&f) ? "Oui" : "Non");  // Oui

    return 0;
}
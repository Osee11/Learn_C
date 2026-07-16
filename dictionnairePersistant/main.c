#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Noeud {
    char mot[50];
    char definition[200];
    struct Noeud *gauche;
    struct Noeud *droit;
} Noeud;

// ── BST (tu les connais !) ──────────────────────────────
Noeud *creer_noeud(const char *mot, const char *definition) { 
    /* TODO */
    Noeud *n = malloc(sizeof(Noeud));
    if(n == NULL){return NULL;}
    strcpy(n->mot,mot);
    strcpy(n->definition,definition);
    n->gauche = NULL;
    n->droit = NULL;

    return n;
 }
Noeud *inserer(Noeud *racine, const char *mot, const char *definition) { 
    /* TODO */
    Noeud *n = racine;
    if(n == NULL){
        return creer_noeud(mot,definition);
    }else{
    while(1){
        if(strcmp(n->mot,mot) > 0){
            if(n->gauche == NULL){
                n->gauche = creer_noeud(mot,definition);
                return racine;
            }else{
                n = n->gauche;
            }
            
        }else if(strcmp(n->mot,mot) < 0){
            if(n->droit != NULL){
                n = n->droit;
            }else{
                n->droit = creer_noeud(mot,definition);
                return racine;
            }
        }else{
            return racine;
        }
    }
}
 }
Noeud *rechercher(Noeud *racine, const char *mot) { 
    /* TODO */
    Noeud * n = racine;
    if(n == NULL) return NULL;
    while (1)
    {
        if(strcmp(n->mot,mot) < 0){
            n = n->droit;
            if(n == NULL){
                printf("Mot introuvable\n");
                return NULL;
            }
        }else if(strcmp(n->mot,mot) > 0){
            n = n->gauche;
            if(n == NULL){
                printf("Mot introuvable\n");
                return NULL;
            }
        }else{
            return n;
        }
    }
    

 }
void afficher(Noeud *racine) { 
    /* TODO */
    if(racine == NULL) return;
    afficher(racine->gauche);
    printf("%s : %s\n",racine->mot,racine->definition);
    afficher(racine->droit);

 }
void liberer(Noeud *racine) { 
    /* TODO */
    if(racine == NULL) return;
    liberer(racine->gauche);
    liberer(racine->droit);
    free(racine);
 }

// ── Fichiers (nouveau !) ────────────────────────────────

// Sauvegarder tout le BST dans un fichier (infixe)
void sauvegarder(Noeud *racine, FILE *f) { 
    /* TODO */
    if(racine == NULL)return;
    sauvegarder(racine->gauche,f);
    fprintf(f,"%s|%s\n",racine->mot,racine->definition);
    sauvegarder(racine->droit,f);
 }

// Charger le fichier et reconstruire le BST
Noeud *charger(const char *nom_fichier) { 
    /* TODO */
    FILE *f = fopen(nom_fichier,"r");
    if(f == NULL) return NULL;
    Noeud *n = NULL;
    char buffer[300];
    char mot[50];
    char definition[200];

    while (fgets(buffer,sizeof(buffer),f) != NULL)
    {
        /*sscanf(buffer,"%s => %s",mot,definition);
        n = inserer(n,mot,definition);*/
        char *sep = strchr(buffer,'|');
        if(sep == NULL)continue;
        *sep = '\0';
        strcpy(mot,buffer);
        strcpy(definition,sep+1);
        n = inserer(n,mot,definition);
    }
    fclose(f);
    return n;
    
 }

// ── Main ────────────────────────────────────────────────
int main() {
    Noeud *dico = NULL;

    // Charger depuis fichier si existe
    dico = charger("dico.txt");

    // Ajouter des mots
    dico = inserer(dico, "chat",    "Animal domestique qui miaule");
    dico = inserer(dico, "arbre",   "Plante avec un tronc et des branches");
    dico = inserer(dico, "voiture", "Véhicule à 4 roues");
    dico = inserer(dico, "zebre",   "Animal rayé noir et blanc");

    // Afficher
    printf("=== Dictionnaire ===\n");
    afficher(dico);

    // Rechercher
    printf("\n=== Recherche ===\n");
    Noeud *res = rechercher(dico, "chat");
    if(res) printf("%s : %s\n", res->mot, res->definition);
    else    printf("Non trouvé\n");

    // Sauvegarder
    printf("\n=== Sauvegarde ===\n");
    FILE *f = fopen("dico.txt", "w");
    if(f != NULL) {
        sauvegarder(dico, f);
        fclose(f);
        printf("Sauvegarde réussie !\n");
    }

    liberer(dico);
    return 0;
}
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// ── Structures ──────────────────────────────────────────
typedef struct Noeud {
    char data;              // ← char cette fois !
    struct Noeud *suivant;
} Noeud;

typedef struct {
    Noeud *sommet;
    int taille;
} Pile;

// ── Fonctions pile (tu les connais !) ───────────────────
void init_pile(Pile *p) { /* TODO */
    if(p != NULL){
        p->sommet = NULL;
        p->taille = 0;
    }
 }

bool est_vide(Pile *p)  { /* TODO */
    if(p != NULL){
        if(p->taille == 0){
            return true;
        }else{
            return false;
        }
    }
    return false;
}
void empiler(Pile *p, char c) { /* TODO */
    if(p == NULL) {
        printf("Erreur\n");
        return;
    }
    Noeud *noeud = malloc(sizeof(Noeud));
    if(noeud == NULL){
        printf("Erreur\n");
        return;
    }
    if(est_vide(p)){
        noeud->data = c;
        noeud->suivant = NULL;
        p->taille++;
        p->sommet = noeud;
    }else{
        noeud->data = c;
        noeud->suivant = p->sommet;
        p->taille++;
        p->sommet = noeud;
    }
    return;
 }
char depiler(Pile *p)   { /* TODO */ 
    if(p == NULL){
        printf("Erreur\n");
        return '\0';
    }
    if(est_vide(p)){
        printf("Erreur,Pile vide\n");
        return '\0';
    }else{
        Noeud *n = p->sommet;
        char c = n->data;
        p->sommet = p->sommet->suivant;
        p->taille--;
        free(n);
        return c;
    }
}
void vider_pile(Pile *p){ /* TODO */ 
    if(p == NULL || est_vide(p)){
        return;
    }
    Noeud *sommet = p->sommet;
    Noeud *suivant;
    while(sommet != NULL){
        suivant = sommet->suivant;
        free(sommet);
        sommet = suivant;
    }
    p->sommet = NULL;
    p->taille = 0;
}

// ── Fonctions utilitaires ───────────────────────────────

// Retourne true si c est un ouvrant
bool est_ouvrant(char c) { /* TODO */
    if(c == '(' || c == '{' || c == '[' ){
        return true;
    }else{
        return false;
    }
 }

// Retourne true si les deux caractères correspondent
bool correspond(char ouvrant, char fermant) { /* TODO */ 
    if((ouvrant == '(' && fermant == ')') || (ouvrant == '{' && fermant == '}') || (ouvrant == '[' && fermant == ']') ){
        return true;
    }else{
        return false;
    }
}

// Fonction principale
bool valider(const char *expr) { /* TODO */ 
    Pile p;
    init_pile(&p);
    for(int n = 0; n < strlen(expr); n++){
        if(est_ouvrant(expr[n])){
            empiler(&p,expr[n]);
        }else{
            if(est_vide(&p)){
                return false;
            }else{
                if(!correspond(depiler(&p),expr[n])){
                    return false;
                }
            }
            
        }
    }
    if(est_vide(&p)){
        return true;
    }else{
        return false;
    }
}

// ── Main ────────────────────────────────────────────────
int main() {
    char *tests[] = {
        "{[()]}",   // ✅
        "{[(])}",   // ❌
        "(())",     // ✅
        "(()",      // ❌
        "",         // ✅ (vide = valide)
        "{[}"       // ❌
    };

    int n = sizeof(tests) / sizeof(tests[0]);

    for (int i = 0; i < n; i++) {
        printf("%-10s → %s\n", tests[i],
               valider(tests[i]) ? "✅ Valide" : "❌ Invalide");
    }

    for (int i = 0, j = 10; i < j; i++, j--) {
        printf("i=%-10d j=%d\n", i, j);
    }

    return 0;
}
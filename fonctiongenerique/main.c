#include <stdio.h>
#include <string.h>

// Afficher un tableau générique
void afficher(void *tab, int taille, size_t taille_elem,
              void (*print)(void *)) { 
                /* TODO */
                for(int i = 0;i < taille;i++){
                    print((char*)tab+i*taille_elem);
                }
             }

// Fonctions d'affichage pour chaque type
void print_int(void *elem)   { 
    /* TODO */
    printf("%d ",*(int*)elem);
 }
void print_float(void *elem) { 
    /* TODO */
    printf("%f ",*(float*)elem);
 }
void print_str(void *elem)   { 
    /* TODO */
    printf("%s ",*(char**)elem);
 }

// Chercher un élément générique
void *chercher(void *tab, int taille, size_t taille_elem,
               void *cible, int (*comparer)(void*, void*)) { 
                /* TODO */
                for(int i = 0;i<taille;i++){
                    if(comparer(cible,(char *)tab+i*taille_elem) == 0){
                        return (char*)tab+i*taille_elem;
                    }
                }
                return NULL;
             }

// Fonctions de comparaison
int comp_int(void *a, void *b)   { 
    /* TODO */
    return *(int*)a - *(int*)b;
 }
int comp_float(void *a, void *b) { 
    /* TODO */
    float s1 = *(float*)a;
    float s2 = *(float*)b;
    if(s1>s2)return 1;
    else if(s1<s2) return -1;
    else return 0;
 }

int main() {
    int    ints[]   = {3, 1, 4, 1, 5};
    printf("Printf :%d\n",*(ints+4)); // type arithmethique
                                        /////Meme chose
    printf("Printf :%d\n",ints[4]); // type standard
    float  floats[] = {3.14, 2.71, 1.41};
    char  *strs[]   = {"chat", "arbre", "zebre"};

    printf("Ints   : ");
    afficher(ints, 5, sizeof(int), print_int);

    printf("Floats : ");
    afficher(floats, 3, sizeof(float), print_float);

    printf("Strings: ");
    afficher(strs, 3, sizeof(char*), print_str);

    // Chercher
    int cible = 4;
    int *res = chercher(ints, 5, sizeof(int), &cible, comp_int);
    if(res) printf("Trouvé : %d\n", *res);
    else    printf("Non trouvé\n");

    return 0;
}
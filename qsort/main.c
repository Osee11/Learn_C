#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void afficher(int tab[], int taille) {
    for(int i = 0; i < taille; i++)
        printf("%d ", tab[i]);
    printf("\n");
}

// Comparaison pour entiers croissant
int comparer_int(const void *a, const void *b) { 
    /* TODO */
    return *(int *)a - *(int *)b;
 }

// Comparaison pour entiers décroissant
int comparer_int_desc(const void *a, const void *b) { 
    /* TODO */
    return *(int *)b - *(int *)a;
 }

// Comparaison pour strings
int comparer_str(const void *a, const void *b) { 
    /* TODO */
    char *s1 = *(char**)a;
    char *s2 = *(char **)b;
    return strcmp(s1,s2);
 }

int main() {
    int tab[] = {5, 2, 8, 1, 9, 3};
    int taille = sizeof(tab) / sizeof(tab[0]);

    printf("Avant      : "); afficher(tab, taille);

    qsort(tab, taille, sizeof(int), comparer_int);
    printf("Croissant  : "); afficher(tab, taille);

    qsort(tab, taille, sizeof(int), comparer_int_desc);
    printf("Décroissant: "); afficher(tab, taille);

    char *mots[] = {"chat", "arbre", "zebre", "banane"};
    int nb_mots = 4;
    qsort(mots, nb_mots, sizeof(char*), comparer_str);
    printf("Mots triés : ");
    for(int i = 0; i < nb_mots; i++)
        printf("%s ", mots[i]);
    printf("\n");

    return 0;
}
#include <stdio.h>

void afficher(int tab[], int taille) {
    for(int i = 0; i < taille; i++)
        printf("%d ", tab[i]);
    printf("\n");
}

// Échanger deux éléments
void echanger(int *a, int *b) { 
    /* TODO */
    int c = *a;
    *a = *b;
    *b = c;
 }

// Partitionner et retourner la position du pivot
int partitionner(int tab[], int gauche, int droite) { 
    /* TODO */
    int pivot = tab[droite];
    int i = gauche -1;
    int j = gauche;
    while(j < droite){
        if(tab[j] < pivot){
            i++;
            echanger(&tab[i],&tab[j]);
        }
            j++;
    }
    echanger(&tab[i+1],&tab[droite]);
    return i+1;
 }

// Quicksort récursif
void quicksort(int tab[], int gauche, int droite) { 
    /* TODO */
    if(gauche >= droite){
        return;
    }
        int position_pivots = partitionner(tab,gauche,droite);
        quicksort(tab,gauche,position_pivots - 1);
        quicksort(tab,position_pivots + 1,droite);
 }

int main() {
    int tab[] = {5, 2, 8, 1, 9, 3};
    int taille = sizeof(tab) / sizeof(tab[0]);

    printf("Avant : "); afficher(tab, taille);
    quicksort(tab, 0, taille - 1);
    printf("Après : "); afficher(tab, taille);

    return 0;
}
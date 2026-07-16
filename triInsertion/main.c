#include <stdio.h>

void afficher(int tab[], int taille) {
    for(int i = 0; i < taille; i++)
        printf("%d ", tab[i]);
    printf("\n");
}

void tri_insertion(int tab[], int taille) {
    /* TODO */
    int carte = 0,j= 0,a = 0;

    for(int i = 1; i<taille;i++){
        carte = tab[i];
        j = i - 1;

        while(j>=0 && tab[j] > carte){
            tab[j+1] = tab[j];
            j--;
        }
        tab[j+1]=carte;

    }
}

int main() {
    int tab[] = {5, 2, 8, 1, 9, 3};
    int taille = sizeof(tab) / sizeof(tab[0]);

    printf("Avant : "); afficher(tab, taille);
    tri_insertion(tab, taille);
    printf("Après : "); afficher(tab, taille);

    return 0;
}
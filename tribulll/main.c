#include <stdio.h>

void afficher(int tab[], int taille) {
    for(int i = 0; i < taille; i++)
        printf("%d ", tab[i]);
    printf("\n");
}

void tri_bulles(int tab[], int taille) {
    /* TODO */ 
    int a = 0,b = 0;
    for(int i = 0;i < taille - 1;i++){
        for(int j = 0;j<taille - 1 - i;j++){
            if(tab[j] > tab[j+1] ){
                a = tab[j+1];
                tab[j+1] = tab[j];
                tab[j] = a;
            }
        }
    }
}

int main() {
    int tab[] = {5, 2, 8, 1,4, 9, 3};
    int taille = sizeof(tab) / sizeof(tab[0]);

    printf("Avant : "); afficher(tab, taille);
    tri_bulles(tab, taille);
    printf("Après : "); afficher(tab, taille);

    return 0;
}

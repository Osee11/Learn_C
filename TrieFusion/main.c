#include <stdio.h>
#include <stdlib.h>

void afficher(int tab[], int taille) {
    for(int i = 0; i < taille; i++)
        printf("%d ", tab[i]);
    printf("\n");
}

// Fusionner deux moitiés triées
void fusionner(int tab[], int gauche, int milieu, int droite) {
    /* TODO */
    int taille_temp1 = (milieu - gauche) + 1;
    int taille_temp2 = droite - milieu;

   

    int *temp1 = malloc(taille_temp1 * sizeof(int));
    int *temp2 = malloc(taille_temp2 * sizeof(int));

     if(temp1 == NULL || temp2 == NULL){
        printf("Erreur\n");
        return;
    }
    for(int i = 0;i<taille_temp1;i++){
        temp1[i] = tab[gauche+i];
    }
    for(int j = 0;j<taille_temp2;j++){
        temp2[j] = tab[milieu + 1 + j];
    }

    int i = 0, j = 0;
    int k = gauche;
    while(i < taille_temp1 && j < taille_temp2){
        if(temp1[i] < temp2[j]){
            tab[k] = temp1[i];
            i++;
            k++;
        }else{
            tab[k] = temp2[j];
            j++;
            k++;
        }
    }
    while(i < taille_temp1){
        tab[k] = temp1[i];
        i++;
        k++;
    }

    while (j < taille_temp2)
    {
        /* code */
        tab[k] = temp2[j];
        j++;
        k++;
    }

    free(temp1);
    free(temp2);
}

// Tri fusion récursif
void tri_fusion(int tab[], int gauche, int droite) {
    /* TODO */
    if(gauche >= droite){
        return;
    }else{
        int milieu = (gauche + droite) / 2;
        tri_fusion(tab,gauche,milieu);
        tri_fusion(tab,milieu+1,droite);
        fusionner(tab,gauche,milieu,droite);
    }
}

int main() {
    int tab[] = {5, 2, 8, 1, 9, 3};
    int taille = sizeof(tab) / sizeof(tab[0]);

    printf("Avant : "); afficher(tab, taille);
    tri_fusion(tab, 0, taille - 1);
    printf("Après : "); afficher(tab, taille);

    return 0;
}
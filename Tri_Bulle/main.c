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
    int taille_gauche = (milieu - gauche) + 1;
    int taille_droite = droite - milieu;

    int *temp1 = malloc(taille_gauche * sizeof(int));
    
    int *temp2 = malloc(taille_droite * sizeof(int));
    if(temp1 == NULL || temp2 == NULL){
        printf("Erreur d'allocation\n");
    }

    for(int i = 0;i<taille_gauche;i++){
        temp1[i] = tab[gauche + i];
    }
    for(int j = 0;j<taille_droite;j++){
        //int t = milieu + 1;
        temp2[j] = tab[milieu + 1 + j];
        //t++;
    }
    int i = 0,j = 0;
    int k = gauche;
    while(i < taille_gauche && j < taille_droite){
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
    while (i < taille_gauche)
    {
        tab[k] = temp1[i];
        i++;
        k++;
    }
    while(j < taille_droite){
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
   }
   int milieu = (gauche + droite) / 2;
    tri_fusion(tab,gauche,milieu);
    tri_fusion(tab,milieu+1,droite);
    fusionner(tab,gauche,milieu,droite);
    
   }
   
   


int main() {
    int tab[] = {5, 2, 8, 1, 9, 3};
    int taille = sizeof(tab) / sizeof(tab[0]);

    printf("Avant : "); afficher(tab, taille);
    tri_fusion(tab, 0, taille - 1);
    printf("Après : "); afficher(tab, taille);

    return 0;
}
#include <stdio.h>

// Recherche binaire → retourne l'index ou -1 si non trouvé
int recherche_binaire(int tab[], int taille, int cible) {
    /* TODO */
    int droite = taille-1;
    int gauche = 0;
    int milieu = (gauche + droite) / 2;

    while(tab[milieu] != cible){
            if(gauche > droite){
                //printf("Inexistant\n");
                return -1;
            }else if(tab[milieu] < cible){
                gauche = milieu + 1;
                milieu = (gauche + droite) / 2;
            }else{
                droite = milieu - 1;
                milieu = (gauche + droite) / 2;
            }
        
    }
    return milieu;
}

int main() {
    int tab[] = {1, 2, 3, 5, 8, 9};  // déjà trié !
    int taille = sizeof(tab) / sizeof(tab[0]);

    printf("Recherche 5  : index %d\n", recherche_binaire(tab, taille, 5));
    printf("Recherche 1  : index %d\n", recherche_binaire(tab, taille, 1));
    printf("Recherche 9  : index %d\n", recherche_binaire(tab, taille, 9));
    printf("Recherche 7  : index %d\n", recherche_binaire(tab, taille, 7));

    return 0;
}
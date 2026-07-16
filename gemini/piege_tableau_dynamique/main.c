#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct Donnee {
    int id;
    char description[100];
} Donnee;

void traiter_paquet_reseau(int nb_elements) {
    // 1. Validation de sécurité basique
    
    if (nb_elements <= 0) {
        printf("Erreur : Quantité invalide\n");
        return;
    }else if(nb_elements > 1000){
        printf("Erreur,trop d'elements risque de overflow\n");
        return;
    }else if(nb_elements > SIZE_MAX / sizeof(Donnee)){
        printf("Erreur,impossible d'allouer tout ces elements au meme moment,risque int overflow\n");
        return;
    }
    

    // 2. Allocation dynamique du tableau
    // Exemple : si nb_elements = 5, on alloue 5 * sizeof(Donnee)
    Donnee *tableau = malloc(nb_elements * sizeof(Donnee));
    if (tableau == NULL) return;

    // 3. Remplissage du tableau avec les données du réseau
    for (int i = 0; i < nb_elements; i++) {
        // On simule la lecture réseau ici
        tableau[i].id = i; 
    }
    printf("Traitement réussi pour %d éléments.\n", nb_elements);
    free(tableau);
}

int main() {
    // Un pirate envoie une valeur extrême pour nb_elements
    // Par exemple : 2147483647 (le maximum d'un int 32-bit) 
    // ou pire... une valeur qui va provoquer un bug mathématique.
    traiter_paquet_reseau(800);
    //traiter_paquet_reseau(1073741825); 
    return 0;
}
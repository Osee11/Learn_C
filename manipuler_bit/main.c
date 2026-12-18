#include <stdio.h>
#include <stdlib.h>

// Fonction utilitaire pour afficher un octet sous forme de 8 bits (interrupteurs)
void afficher_bits(unsigned char octet) {
    printf("État de l'hôtel : [ ");
    for (int i = 7; i >= 0; i--) {
        printf("%d ", (octet >> i) & 1);
    }
    printf("] (Valeur décimale : %d)\n\n", octet);
}

int main() {
    unsigned char hotel = 0; // Au départ, toutes les chambres sont vides (00000000)
    int choix, chambre;

    printf("=== BIENVENUE DANS LE SIMULATEUR DE BITS (L'HÔTEL) ===\n");
    
    while (1) {
        afficher_bits(hotel);
        
        printf("1. Louer une chambre (Opérateur | )\n");
        printf("2. Vérifier une chambre (Opérateur & )\n");
        printf("3. Libérer une chambre (Opérateurs ~ et & )\n");
        printf("4. Quitter\n");
        printf("Votre choix : ");
        if (scanf("%d", &choix) != 1) break;

        if (choix == 4) break;

        printf("Entrez le numéro de la chambre (de 0 à 7) : ");
        scanf("%d", &chambre);

        if (chambre < 0 || chambre > 7) {
            printf("⚠️ Erreur : Chambre invalide (entre 0 et 7 uniquement).\n\n");
            continue;
        }

        // 1 << chambre crée notre cible (ex: pour 3 -> 00001000)
        unsigned char cible = (1 << chambre); 

        switch (choix) {
            case 1:
                printf("\n[ACTION] Louer la chambre %d\n", chambre);
                printf("Calcul : hotel = hotel | (1 << %d)\n", chambre);
                // Le OU (|) force le bit cible à passer à 1
                hotel = hotel | cible; 
                break;

            case 2:
                printf("\n[ACTION] Vérifier la chambre %d\n", chambre);
                printf("Calcul : hotel & (1 << %d)\n", chambre);
                // Le ET (&) isole le bit qui nous intéresse
                if (hotel & cible) {
                    printf("➡️ Résultat : Le bit est à 1. La chambre %d est OCCUPÉE ! ❌\n\n", chambre);
                } else {
                    printf("➡️ Résultat : Le maille vaut 0. La chambre %d est LIBRE !  \n\n", chambre);
                }
                break;

            case 3:
                printf("\n[ACTION] Libérer la chambre %d\n", chambre);
                printf("Calcul : hotel = hotel & ~(1 << %d)\n", chambre);
                // ~cible inverse les bits (ex: 11110111), puis le ET (&) éteint la cible
                hotel = hotel & (~cible);
                break;

            default:
                printf("Choix inconnu.\n\n");
        }
    }

    printf("Merci d'avoir joué avec les bits !\n");
    return 0;
}
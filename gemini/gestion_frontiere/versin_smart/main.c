#include <stdio.h>
#include <string.h>

void combiner_noms(char *prenom, char *nom) {
    char nom_complet[40]; // On réserve 40 octets
    
    // On vide le tableau pour être propre
    memset(nom_complet, 0, sizeof(nom_complet)); 

    // On copie le prénom, puis on ajoute un espace, puis le nom
   /*strcpy(nom_complet, prenom);
    strcat(nom_complet, " ");
    strcat(nom_complet, nom);*/

    int ecrit = snprintf(nom_complet,sizeof(nom_complet),"%s %s",prenom,nom);
    printf("sizeof nom_complet : %lu\ntaille de retour de snprintf: %i\n",sizeof(nom_complet),ecrit);
    if(ecrit >= (int)sizeof(nom_complet)){
        printf("[Attention] Nom tronquee par mesure de securitee\n");
    }

    printf("Patient enregistré : %s\n", nom_complet);
}

int main() {
    // Un utilisateur malveillant s'inscrit avec des données très longues
    char prenom_long[] = "Jean-Baptiste-Alexandre-Emmanuel"; // 32 caractères
    char nom_long[] = "De-La-Rochefoucauld-Sainte-Aulaire"; // 34 caractères

    combiner_noms(prenom_long, nom_long);
    return 0;
}
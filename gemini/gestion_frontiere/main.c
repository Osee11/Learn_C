#include <stdio.h>
#include <string.h>

void combiner_noms(char *prenom, char *nom) {
    char nom_complet[40]; // On réserve 40 octets
    
    // On vide le tableau pour être propre
    memset(nom_complet, 0, sizeof(nom_complet)); 

    // On copie le prénom, puis on ajoute un espace, puis le nom
    size_t taill = strlen(prenom) + strlen(nom);
    if(taill >= sizeof(nom_complet)){
    size_t taille = (sizeof(nom_complet) / 2);
    printf("%lu\n",sizeof(nom_complet));
    printf("%lu et %lu\n",taill,taille);
    strncat(nom_complet,prenom,taille);
    strcat(nom_complet," ");
    strncat(nom_complet,nom,taille - 1);
    }else{
        sprintf(nom_complet,"%s %s",prenom,nom);
    }
    

    printf("Patient enregistré : %s\n", nom_complet);
}

int main() {
    // Un utilisateur malveillant s'inscrit avec des données très longues
    char prenom_long[] = "Jean-Baptiste-Alexandre-Emmanuel"; // 32 caractères
    char nom_long[] = "De-La-Rochefoucauld-Sainte-Aulaire"; // 34 caractères

    combiner_noms(prenom_long,nom_long);

    char prenom[] = "Osil";
    char nom[] = "Precieux";
    combiner_noms(prenom,nom);
    return 0;
}

/*if(taille >= strlen(nom_complet)){
        printf("Reduisez un peu le prenom et le nom\n");
        return;
    }
    strncat(nom_complet, prenom,strlen(prenom));
    strcat(nom_complet," ");
    strncat(nom_complet,nom,strlen(nom));
*/
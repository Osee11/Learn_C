#include <stdio.h>
#include <string.h>

void sanitariser_texte(char *texte) {
    // À TOI DE JOUER :
    if(texte == NULL){perror("Erreur");return;}
    // 1. Calcule la taille de la chaîne de manière sûre.
    size_t taille = strlen(texte);
    for (size_t i = 0; i < taille; i++)
    {
        /* code */
        int valide = 0;
        char c = texte[i];
    if((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9')){
        valide = 1;
    }
    
        if(!valide){
            texte[i] = ' ';
        }
    }
    // 3. Si le caractère n'est pas une lettre (a-z, A-Z) ou un chiffre (0-9), 
    //    remplace-le par un espace ' '.
}

int main() {
    char message_dangereux[] = "Bonjour USER123 !; DROP TABLE Patients; --";
    
    printf("Avant : %s\n", message_dangereux);
    sanitariser_texte(message_dangereux);
    printf("Apres : %s\n", message_dangereux);
    
    return 0;
}
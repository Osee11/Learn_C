#include <stdio.h>
#include <string.h>

char maj[] = {'A','B','C','D','E','F','G','H','I','J','K','L','M','N','O','P','Q','R','S','T','U','V','W',
    'X','Y','Z'};
char min[] = {'a','b','c','d','e','f','g','h','i','j','k','l','m','n','o','p','q','r','s','t','u','v','w',
    'x','y','z'};
char chiff[] = {'0','1','2','3','4','5','6','7','8','9'};
void sanitariser_texte(char *texte) {
    // À TOI DE JOUER :
    if(texte == NULL){perror("Erreur");return;}
    // 1. Calcule la taille de la chaîne de manière sûre.
    size_t taille = strlen(texte);
    printf("Taille : %lu\n",taille);
    // 2. Parcours la chaîne caractère par caractère.
    for(size_t i = 0; i < taille; i++){
        int valide = 0;

        for(size_t j = 0; j < sizeof(maj);j++){
            if(texte[i] == maj[j]){valide = 1;break;}
        }
        if(!valide){
            for(size_t o = 0; o < sizeof(min); o++){
                if(texte[i] == min[o]){
                    valide = 1;
                    break;
                }
            }
        }
        if(!valide){
            for (size_t j = 0; j < sizeof(chiff); j++)
            {
                if(texte[i] == chiff[j]){
                    valide = 1;
                    break;
                }
            }  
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
#include <stdio.h>
#include <string.h>

void journaliser_entree(char *entree_utilisateur) {
    // On affiche l'entrée directement pour la mettre dans les logs
    //printf(entree_utilisateur);
    printf("%s",entree_utilisateur); 
    printf("\n");
}

int main() {
    // Imagine que l'utilisateur malveillant tape ceci :
    char chaine_piegee[] = "%x %x %x %x %p %s"; 
    
    journaliser_entree(chaine_piegee);
    return 0;
}
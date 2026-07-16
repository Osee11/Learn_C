#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void verifier_connexion(char *input_utilisateur) {
    int cookie_de_securite = 0x41414141; // Un nombre secret de vérification
    char tampon_connexion[16];           // Le tampon pour stocker l'identifiant
    //char *fin;
    
    // On copie l'entrée de l'utilisateur dans le tampon
    //strcpy(tampon_connexion, input_utilisateur);
    snprintf(tampon_connexion,sizeof(tampon_connexion),"%s",input_utilisateur);
    /*long l = strtol(tampon_connexion,&fin,16);
    printf("0x%lx\n",l);*/
    //printf("cookie actu : %i\n",cookie_de_securite);
    // On vérifie si le cookie de sécurité a été modifié
    if (cookie_de_securite != 0x41414141) {
        printf("ALERTE : Tentative de piratage détectée ! Pile corrompue.\n");
    } else {
        printf("Connexion réussie pour le jeton : %s\n", tampon_connexion);
    }
}

int main() {
    // Le pirate envoie un identifiant étrange...
    char jeton_pirate[] = "AideMoiAEntrerLaDedans!!!"; 
    
    verifier_connexion(jeton_pirate);
    return 0;
}
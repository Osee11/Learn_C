//gets au lieu de fgets ou scanf
//faire if (strlen(password) >= 20 , est un peu tard , quelqu'un de malveilant peut deja passer 
//l'adresse memoire de sa fonction ou d'un autre programme  ainsi le programme saute directement sur 
//l4adresse
//correction
#include <stdio.h>
#include <string.h>

void gerer_mot_de_passe() {
    char password[20];
    
    printf("Entrez votre mot de passe : ");
    // Lecture de l'entrée utilisateur
    //gets(password);
    fgets(password,sizeof(password),stdin);

    /*if (strlen(password) >= 20) {
        printf("Erreur : Mot de passe trop long !\n");
    } else {*/
        printf("Mot de passe [%s] enregistré avec succès.\n",password);

    //}
}

int main(){
    gerer_mot_de_passe();
    
    return 0;
}


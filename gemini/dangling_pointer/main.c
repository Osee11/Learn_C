#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Session {
    int id_utilisateur;
    char token[30];
} Session;

Session *session_globale = NULL;

void fermer_session() {
    if (session_globale != NULL) {
        session_globale->id_utilisateur = -1;
        memset(session_globale->token,0,sizeof(session_globale->token));
        free(session_globale);
        session_globale = NULL;
        printf("Session libérée avec succès.\n");
    }else{
        printf("Erreur\nSession deja nul\n");
        return;
    }
}

void verifier_acces() {
    // On vérifie si l'utilisateur a le droit d'accéder au système
    if(session_globale == NULL){
        printf("Erreur\nSession null\n");
        return;
    }else{
        if (session_globale->id_utilisateur == 1337) {
        printf("Accès Admin accordé ! Contenu secret affiché.\n");
    }else if(session_globale->id_utilisateur < 0){
        printf("Session expiree\n");
        return;
    }
     else {
        printf("Accès standard.\n");
    }
    }
    
}

int main() {
    // 1. Connexion de l'admin
    session_globale = malloc(sizeof(Session));
    if(session_globale == NULL){perror("Erreur");return -1;}
    session_globale->id_utilisateur = 1337;
    strncpy(session_globale->token, "SECRET_TOKEN_XYZ",sizeof(session_globale->token));

    // 2. L'admin se déconnecte
    fermer_session();

    // 3. Une autre fonction s'exécute plus tard dans le code...
    verifier_acces(); 

    return 0;
}
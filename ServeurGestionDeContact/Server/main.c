#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <pthread.h>


#define PORT 8080
#define BUFFER_SIZE 1024

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// ─── STRUCTURE ───────────────────────────────────────────

typedef struct {
    int client_fd;
} ArgThread;

typedef struct Contact {
    char nom[50];
    char telephone[20];
    struct Contact *gauche;
    struct Contact *droite;
} Contact;

// ─── FONCTIONS BST ───────────────────────────────────────

Contact *creer_contact(char *nom, char *telephone) {
    // TODO : allouer un Contact avec malloc
    // → copier nom avec strcpy
    // → copier telephone avec strcpy
    // → gauche = droite = NULL
    // → retourner le pointeur
    Contact *contact = malloc(sizeof(Contact));
    if(contact == NULL){
        perror("Erreur d'allocation");
        return NULL;
    }
    strcpy(contact->nom,nom);
    strcpy(contact->telephone,telephone);
    contact->gauche = NULL;
    contact->droite = NULL;
    return contact;
}

Contact *inserer(Contact *racine, char *nom, char *telephone) {
    // TODO : si racine == NULL → retourner creer_contact()
    // → strcmp(nom, racine->nom) < 0 → aller à gauche
    // → strcmp(nom, racine->nom) > 0 → aller à droite
    // → == 0 → contact existe déjà, ne rien faire
    // → retourner racine
    if(racine == NULL){
        return creer_contact(nom,telephone);
    }else{
        int strc = strcmp(nom,racine->nom);
        if(strc == 0)return racine;
        if(strc < 0) {racine->gauche = inserer(racine->gauche,nom,telephone);}
        else{
         racine->droite = inserer(racine->droite,nom,telephone);}
         return racine;
    }
}

Contact *chercher(Contact *racine, char *nom) {
    // TODO : si racine == NULL → retourner NULL
    // → strcmp(nom, racine->nom) == 0 → retourner racine
    // → < 0 → chercher à gauche
    // → > 0 → chercher à droite
    if(racine == NULL){
        printf("Racine vide\n");
        return NULL;
    }else{
        Contact *contact = racine;
        int strc = strcmp(nom,racine->nom);
        if(strc == 0)return racine;
        if(strc < 0)return chercher(racine->gauche,nom);
        return chercher(racine->droite,nom);
}
}

Contact *minimum(Contact *racine) {
    // TODO : descendre tout à gauche jusqu'à NULL
    // → retourner le nœud le plus à gauche
    if(racine == NULL){
        printf("Racine vide\n");
        return NULL;
    }else{
        Contact *gauche = racine;
        Contact *next = gauche->gauche;
        while(1){
            if(next == NULL){
                return gauche;
            }else{
                gauche = next;
                next = next->gauche;        
            }
        }
    }
}

Contact *supprimer(Contact *racine, char *nom) {
    if (racine == NULL) return NULL;

    if (strcmp(nom,racine->nom) < 0) {
        racine->gauche = supprimer(racine->gauche, nom);
    }
    else if (strcmp(nom,racine->nom) > 0) {
        racine->droite = supprimer(racine->droite, nom);
    }
    else {  // trouvé
        if (racine->gauche == NULL) {
            Contact *droite = racine->droite;
            free(racine);
            return droite;
        }
        else if (racine->droite == NULL) {
            Contact *gauche = racine->gauche;
            free(racine);
            return gauche;
        }
        else {
            Contact *minimu = minimum(racine->droite);
            strcpy(racine->nom, minimu->nom);
            strcpy(racine->telephone, minimu->telephone);
            racine->droite = supprimer(racine->droite, minimu->nom);
            // PAS de free(minimu) ici !
        }
    }
    return racine;
}

void lister(Contact *racine, char *reponse) {
    // TODO : parcours infixe
    // → si racine == NULL → return
    // → lister(gauche)
    // → sprintf une ligne "nom : telephone\n"
    // → strcat dans reponse
    // → lister(droite)
    char ligne[100];
    if(racine == NULL)return;
    lister(racine->gauche,reponse);
    sprintf(ligne,"%s : %s\n",racine->nom,racine->telephone);
    strcat(reponse,ligne);
    lister(racine->droite,reponse);
}

// ─── FICHIERS ─────────────────────────────────────────────
Contact *racine = NULL; // BST global

void sauvegarder(Contact *racine, FILE *fichier) {
    // parcours infixe → écrire dans le fichier
    if (racine == NULL) return;
    sauvegarder(racine->gauche, fichier);
    // TODO : fprintf pour écrire "nom|telephone\n"
    fprintf(fichier,"%s|%s\n",racine->nom,racine->telephone);
    sauvegarder(racine->droite, fichier);
}

void sauvegarder_fichier(Contact *racine, char *chemin) {
    // TODO : ouvrir le fichier en écriture "w"
    FILE *f = fopen(chemin,"w");
    // → vérifier NULL
    if(f == NULL)return;
    // → appeler sauvegarder(racine, fichier)
    sauvegarder(racine,f);
    // → fclose
    fclose(f);
}

void charger(char *chemin) {
    // TODO : ouvrir le fichier en lecture "r"
    FILE *f = fopen(chemin,"r");
    // → si NULL → fichier inexistant, pas d'erreur, juste return
    if(f == NULL)return;
    char ligne[100];
    char nom[50], telephone[20];
    // TODO : boucle fgets ligne par ligne
    while(fgets(ligne,100,f) != NULL){
    //   → sscanf(ligne, "%[^|]|%s", nom, telephone)
    sscanf(ligne,"%[^|]|%s",nom,telephone);
    //   → racine = inserer(racine, nom, telephone)
    racine = inserer(racine,nom,telephone);
}
    // → fclose
    fclose(f);

}

// ─── TRAITER COMMANDE ────────────────────────────────────


void traiter_commande(char *buffer, char *reponse) {
    char commande[20], nom[50], telephone[20];
    memset(commande, 0, sizeof(commande));
    memset(nom, 0, sizeof(nom));
    memset(telephone, 0, sizeof(telephone));

    sscanf(buffer, "%s %s %s", commande, nom, telephone);

    if (strcmp(commande, "AJOUTER") == 0) {
        if (strlen(nom) < 1 || strlen(telephone) < 1) {
            sprintf(reponse, "Usage : AJOUTER <nom> <telephone>");
        } else {
            // TODO : appeler inserer()
            //inserer()
           racine = inserer(racine,nom,telephone);
           sauvegarder_fichier(racine, "contacts.txt");
           if(racine == NULL)sprintf(reponse,"Erreur lors de l'ajout");
            // → sprintf(reponse, "Contact %s ajouté ✅", nom)
            else {sprintf(reponse,"Contact %s ajoutee avec success",nom);}
        }

    } else if (strcmp(commande, "CHERCHER") == 0) {
        if (strlen(nom) < 1) {
            sprintf(reponse, "Usage : CHERCHER <nom>");
        } else {
            // TODO : appeler chercher()
            Contact *seach = chercher(racine,nom);
            // → si trouvé : sprintf(reponse, "%s : %s", nom, telephone)
            // → sinon     : sprintf(reponse, "Contact %s introuvable", nom)
            if(seach != NULL){
                sprintf(reponse, "%s : %s", seach->nom, seach->telephone);
            }else{
                sprintf(reponse, "Contact %s introuvable", nom);
            }
        }

    } else if (strcmp(commande, "LISTER") == 0) {
        // TODO : si racine == NULL → "Aucun contact"
        if(racine == NULL){
            sprintf(reponse,"Aucun contact disponible");
        }
        // → sinon appeler lister(racine, reponse)
        else{
            lister(racine,reponse);
        }

    } else if (strcmp(commande, "SUPPRIMER") == 0) {
        if (strlen(nom) < 1) {
            sprintf(reponse, "Usage : SUPPRIMER <nom>");
        } else {
            // TODO : appeler supprimer()
            racine = supprimer(racine,nom);
            sauvegarder_fichier(racine, "contacts.txt");
            // → sprintf(reponse, "Contact %s supprimé", nom)
           // if(racine == NULL)
            sprintf(reponse, "Contact %s supprimé", nom);}
        

    } else {
        sprintf(reponse, "Commande inconnue");
    }
}
void *gerer_client(void *arg) {
    // TODO : extraire client_fd depuis arg
    int client_fd = ((ArgThread*)arg)->client_fd;
    // → free(arg)
    free(arg);

    char buffer[BUFFER_SIZE];
    char reponse[BUFFER_SIZE];

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        memset(reponse, 0, BUFFER_SIZE);

        // TODO : recv() → si <= 0 : break
        ssize_t receive = recv(client_fd,buffer,BUFFER_SIZE,0);
        if(receive <= 0){
            break;
        }

        printf("> Client %d : %s\n", client_fd, buffer);

        // TODO : vérifier "exit" → break
        if(strncmp(buffer,"exit",4) == 0){
            sprintf(reponse,"Arret demandee");
            break;
        }

        // TODO : pthread_mutex_lock(&mutex)
        // TODO : traiter_commande(buffer, reponse)
        // TODO : pthread_mutex_unlock(&mutex)
        pthread_mutex_lock(&mutex);
        traiter_commande(buffer,reponse);
        pthread_mutex_unlock(&mutex);

        // TODO : send(reponse)
        ssize_t sender = send(client_fd,reponse,BUFFER_SIZE,0);
        if(sender == -1){
            break;
        }

    }

    // TODO : close(client_fd)
    close(client_fd);
    printf("Client %d déconnecté\n", client_fd);
    return NULL;
}

// ─── MAIN ────────────────────────────────────────────────

int main() {
    int serveur_fd, client_fd;
    struct sockaddr_in adresse;
    char buffer[BUFFER_SIZE];
    char reponse[BUFFER_SIZE];

    serveur_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (serveur_fd == -1) { perror("Erreur socket"); return -1; }

    adresse.sin_family = AF_INET;
    adresse.sin_addr.s_addr = INADDR_ANY;
    adresse.sin_port = htons(PORT);

    if (bind(serveur_fd, (struct sockaddr*)&adresse, sizeof(adresse)) < 0) {
        perror("Erreur bind"); return -1;
    }
    listen(serveur_fd, 6);
    charger("contacts.txt");
    printf("Contact chargee avec success\n");
    printf("Serveur en attente sur le port %d...\n", PORT);

    
    while (1) {
        int client_fd = accept(serveur_fd,NULL,NULL);

        printf("Nouveau client connectee\n");
        pthread_t thread;

        ArgThread *arg = malloc(sizeof(ArgThread));
        if(arg == NULL)return -1;
        arg->client_fd = client_fd;
        pthread_create(&thread,NULL,gerer_client,arg);
        pthread_detach(thread);
    }

    close(client_fd);
    close(serveur_fd);
    return 0;
}
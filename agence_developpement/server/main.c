#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>
#include <stdlib.h>
#include <time.h>

#define PORT 8080
#define BUFFER_SIZE 1024

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_dev = PTHREAD_MUTEX_INITIALIZER;


typedef struct {
    int  client_fd;
    char nom[50];      // rempli après CONNEXION
    int  est_chef;     // 1 si chef, 0 sinon
} ArgTh;

typedef struct Dev_co{
    char nom[50];
    struct Dev_co *gauche;
    struct Dev_co *droite;
} Dev_co;

typedef struct Tache {
    char titre[100];
    char assigne[50];    // nom du développeur
    char priorite[10];   // HAUTE, MOYENNE, BASSE
    char statut[10];     // TODO, EN_COURS, TERMINE
    char date_ajout[30];
    struct Tache *gauche;
    struct Tache *droite;
} Tache;

typedef struct arg{
    int client_fd;
}arg;

void sauvegarder_racine(Tache *racine,FILE *f);
void sauvegarder_File(char *chemin);
void charger(Tache *racine,FILE *f);
void charger_file(char *chemin);


//____________________________________Code Dev_co________________________
Dev_co *creer_Dev_co(char *nom){
    Dev_co *dev = malloc(sizeof(Dev_co));
    if(dev == NULL)return NULL;
    strncpy(dev->nom,nom,sizeof(dev->nom));
    dev->nom[sizeof(dev->nom) -1] = '\0';
    dev->gauche = NULL;
    dev->droite = NULL;
    return dev;
}

Dev_co *ajouter_dev_connect(Dev_co *racine,char *nom){
    if(racine == NULL){
        return racine = creer_Dev_co(nom);
    }
    int strcp = strcmp(nom,racine->nom);
    if(strcp < 0){
        return racine->gauche = ajouter_dev_connect(racine->gauche,nom);
    }else if(strcp > 0){
        return racine->droite = ajouter_dev_connect(racine->droite,nom);
    }else{
        return racine;
    }
}

Dev_co *enlever_dev_conn(Dev_co *racine,char *nom){
    if(racine == NULL)return NULL;
    int strc = strcmp(nom,racine->nom);
    if(strc < 0){
        racine->gauche = enlever_dev_conn(racine->gauche,nom);
    }else if(strc > 0){
        racine->droite = enlever_dev_conn(racine->droite,nom);
    }else if(strc == 0){
        if(racine->gauche == NULL){
            Dev_co *droite = racine->droite;
            free(racine);
            return droite;
        }else if (racine->droite == NULL){
            Dev_co *gauche = racine->gauche;
            free(racine);
            return gauche;
        }else{
            Dev_co *minimum_dr = racine->droite;
            Dev_co *temp = minimum_dr->gauche;
            while(temp != NULL){
                minimum_dr = temp;
                temp = temp->gauche;
            }
            strcpy(racine->nom,minimum_dr->nom);
            racine->droite = enlever_dev_conn(racine->droite,nom);
        }
    }
    return racine;
}

Dev_co *chercher_dev_co(Dev_co *racine,char *nom){
    if(racine == NULL)return NULL;
    Dev_co *search = racine;


        int cmp = strcmp(nom,search->nom);
        if(cmp < 0){
            search = chercher_dev_co(racine->gauche,nom);
        }else if(cmp > 0){
            search = chercher_dev_co(racine->droite,nom);
        }else if(cmp == 0){
            return search;
        }
        if(search == NULL){
            return NULL;
        }
    
    return search;
}
//____________________________________Fin________________________________


//_______________________________________Code login______________________


ArgTh *creer_arg(char *nom){
    ArgTh *arg = malloc(sizeof(ArgTh));
    if(arg == NULL){perror("Erreur d'allocation");return NULL;}
    strncpy(arg->nom,nom,sizeof(arg->nom)-1);
    arg->nom[sizeof(arg->nom)-1] = '\0';
    arg->est_chef = 0;
    arg->client_fd = -1;
    return arg;
}



//________________________________Code Tache______________________________________

Tache *creer_tache(char *titre,char *assigne,char *priorite,char *statut,char *date_ajout){
    Tache *tache = malloc(sizeof(Tache));
    if(tache == NULL){
        perror("Erreur d'allocation memoire");
        return NULL;
    }
    strncpy(tache->titre,titre,sizeof(tache->titre)-1);
    strncpy(tache->assigne,assigne,sizeof(tache->assigne)-1);
    strncpy(tache->priorite,priorite,sizeof(tache->priorite)-1);
    strncpy(tache->statut,statut,sizeof(tache->statut)-1);
    strncpy(tache->date_ajout,date_ajout,sizeof(tache->date_ajout)-1);
    tache->titre[sizeof(tache->titre) - 1] = '\0';
    tache->assigne[sizeof(tache->assigne) - 1] = '\0';
    tache->priorite[sizeof(tache->priorite) - 1] = '\0';
    tache->statut[sizeof(tache->statut)-1] = '\0';
    tache->gauche = NULL;
    tache->droite = NULL;
    return tache;
}
Tache *inserer_tache(Tache *racine,char *titre,char *assigne,char *priorite,char *statut,char *date){
    char date_ajout[30];
    if(date == NULL){
        time_t t = time(NULL);
        struct tm *localtm = localtime(&t);
        strftime(date_ajout,sizeof(date_ajout),"%d/%m/%Y %H:%M",localtm);
    }else{
        strncpy(date_ajout,date,sizeof(date_ajout)- 1);
        date_ajout[sizeof(date_ajout) - 1] = '\0';
    }
    if(racine == NULL){
        racine = creer_tache(titre,assigne,priorite,statut,date_ajout);
        return racine;
    }else{
        int strcp = strcmp(titre,racine->titre);
        if(strcp < 0){
            racine->gauche = inserer_tache(racine->gauche,titre,assigne,priorite,statut,date_ajout);
        }else if(strcp > 0){
            racine->droite = inserer_tache(racine->droite,titre,assigne,priorite,statut,date_ajout);
        }else{
            return NULL;
        }
    }
    return racine;
}

Tache *chercher_tache_Par_titre(Tache *racine,char *titre){
    if(racine == NULL)return NULL;

    int cmp = strcmp(titre,racine->titre);
    if(cmp < 0){
        return chercher_tache_Par_titre(racine->gauche,titre);
    }else if(cmp > 0) {return chercher_tache_Par_titre(racine->droite,titre);}
    else{
        return racine;
    }
}

Tache *chercher(Tache *racine,char *titre){
    if(racine == NULL)return NULL;
    Tache *temp = racine;

    while(temp != NULL){
        int cmp = strcmp(titre,temp->titre);
        if(cmp < 0){
            temp = temp->gauche;
        }else if (cmp > 0){
            temp = temp->droite;
        }else{
            return temp;
        }
    }
    return NULL;
}

/*Tache *chercher_Par_nom_dev(Tache *racine,char *nom){
    if(racine == NULL)return NULL;
    int cmp = strcmp(nom,racine->assigne);
    if(cmp < 0){
        return chercher_Par_nom_dev(racine->gauche,nom);
    }else if(cmp > 0){
        return chercher_Par_nom_dev(racine->droite,nom);
    }else{
        return racine;
    }
}*/
Tache *minimum(Tache *racine){
    if(racine == NULL)return NULL;
    Tache *temp = racine;
    Tache *temp2;
    while(temp != NULL){
        temp2 = temp;
        temp = temp->gauche;
    }
    return temp2;
}

Tache *supprimer_tache(Tache *racine,char *titre){
    if(racine == NULL)return NULL;
    int cmp = strcmp(titre,racine->titre);
    if(cmp < 0){
        racine->gauche = supprimer_tache(racine->gauche,titre);
    }else if(cmp > 0){
        racine->droite = supprimer_tache(racine->droite,titre);
    }else{
        if(racine->gauche == NULL){
            Tache * droite = racine->droite;
            free(racine);
            return droite;
        }else if(racine->droite == NULL){
            Tache * gauche = racine->gauche;
            free(racine);
            return gauche;
        }else{
            Tache *mini = minimum(racine->droite);
            strncpy(racine->titre,mini->titre,sizeof(racine->titre));
            strncpy(racine->assigne,mini->assigne,sizeof(racine->assigne));
            strncpy(racine->priorite,mini->priorite,sizeof(racine->priorite));
            strncpy(racine->statut,mini->statut,sizeof(racine->statut));
            strncpy(racine->date_ajout,mini->date_ajout,sizeof(racine->date_ajout));
            racine->titre[sizeof(racine->titre) - 1] = '\0';
            racine->assigne[sizeof(racine->assigne) - 1] = '\0';

            racine->droite = supprimer_tache(racine->droite,mini->titre);
            return racine;
            //Ou  mieux :
            /*
            Deuxieme methode smart dans text.txt __v1__
            */
        }
    }
    return racine;
}

void lister_tout(Tache *racine,char *reponse,size_t taille_max){
    if(racine == NULL)return;
    lister_tout(racine->gauche,reponse,taille_max);
        char ligne[220];
        snprintf(ligne,sizeof(ligne),"%s %s %s %s %s\n",racine->titre,racine->assigne,racine->priorite,
        racine->statut,racine->date_ajout);
        size_t current_len = strlen(reponse);
        if(taille_max > current_len +1){
            size_t espace_restant = taille_max - current_len-1;
            strncat(reponse,ligne,espace_restant);
        }
        
    lister_tout(racine->droite,reponse,taille_max);
}

void lister(Tache *racine,char *nom_dev,char *reponse,size_t taille_max){
    if(racine == NULL)return;
    lister(racine->gauche,nom_dev,reponse,taille_max);
    if(strcmp(nom_dev,racine->assigne) == 0){
        char ligne[220];
        snprintf(ligne,sizeof(ligne),"%s %s %s %s %s\n",racine->titre,racine->assigne,racine->priorite,
        racine->statut,racine->date_ajout);
        size_t current_len = strlen(reponse);
        if(taille_max > current_len +1){
            size_t espace_restant = taille_max - current_len-1;
            strncat(reponse,ligne,espace_restant);
        }
    }
    lister(racine->droite,nom_dev,reponse,taille_max);
}

//______________________________________Ou bien_____________________________________
/*
Deuxieme methode smart dans text.txt _____v2______
*/
//_________________________________________Fin______________________________________

Tache *update_statut(Tache *racine,char *titre,char *nouveau_statut,char *nom_dev){
    if(racine == NULL)return NULL;
    Tache *search = chercher(racine,titre);
    if(search == NULL)return NULL;
    if(strcmp(search->assigne,nom_dev) == 0){
        strncpy(search->statut,nouveau_statut,sizeof(search->statut)-1);
        search->statut[sizeof(search->statut)-1] = '\0';
        return racine;
    }else{
        return NULL;
    }
    
}
//________________________________Fin code tache_________________________

int valider_choix(char *valeur,const char *valides[], int nb) {
    for (int i = 0; i < nb; i++) {
        if (strcmp(valeur, valides[i]) == 0) return 1;
    }
    return 0;
}

//_________________________________Vif du sujet_________________________________
Tache *racine = NULL;
Dev_co *racine_dev = NULL;
const char *statut_valide[] = {"TODO","EN_COURS","TERMINE"};
const char *priorite_valide[] = {"HAUTE","MOYENNE", "BASSE"};
int taille_tab_priorite = sizeof(priorite_valide) / sizeof(priorite_valide[0]);
int taille_tab_statut = sizeof(statut_valide) / sizeof(statut_valide[0]);

void traiter_commande(char *buffer,char *reponse,int est_chef,char *nom){
    char cmd[17] = {0},titre[100] = {0},assigne[50] = {0},priorite[10] = {0},statut[10] = {0};
    size_t taille_buffer = BUFFER_SIZE - strlen(reponse);
    //if(sscanf(buffer,"%16s %99s %49s %9s %9s",cmd,titre,assigne,priorite,statut) <= 5){
    sscanf(buffer,"%16s %99s %49s %9s %9s",cmd,titre,assigne,priorite,statut);
        if(strncmp(cmd,"AJOUTER",7) == 0){
            if(est_chef){
                if(strlen(titre) < 1|| strlen(assigne) < 1 || strlen(priorite) < 1 ){
                    snprintf(reponse,taille_buffer,"FORMAT INCORRECT\nAJOUTER <Titre tache> <Nom du preneur> <Priorite>");
                    return;
                 }else{
                    if(valider_choix(priorite,priorite_valide,taille_tab_priorite) == 1){
                        racine = inserer_tache(racine,titre,assigne,priorite,"TODO",NULL);
                        if(racine != NULL){
                        snprintf(reponse,taille_buffer,"Tache ajoutee avec succes pour le dev %s",assigne);
                        sauvegarder_File("ListeTache.txt");
                        return;
                        }else{
                        snprintf(reponse,taille_buffer,"Erreur lors de l'ajout de tache");
                        return;
                        }
                    }else{
                        snprintf(reponse,taille_buffer,"Priorite inconnues");
                        return;
                    }
                 }
            }else{
                snprintf(reponse,taille_buffer,"Erreur!\nVous ne pouvez pas assigner des taches");
                return;
            }

        }else if(strncmp(cmd,"SUPPRIMER",9) == 0){
            if(strlen(titre) < 1){
                snprintf(reponse,taille_buffer,"Format incorrect...Nom de tache requis\nSUPPRIMER <nom de la tache>");
            }else{
                Tache *search = chercher_tache_Par_titre(racine,titre);
                if(search == NULL){
                    snprintf(reponse,taille_buffer,"Aucune tache de ce nom");
                }else{
                    racine = supprimer_tache(racine,titre);
                    search = chercher(racine,titre);
                    if(search == NULL){
                        snprintf(reponse,taille_buffer,"Suppression reussi");
                        sauvegarder_File("ListeTache.txt");
                    }else{
                        snprintf(reponse,taille_buffer,"Une erreur inconnue lors de la suppression");
                    }
                }
            }
        }else if(strncmp(cmd,"LISTER_TOUT",11) == 0){
            if(est_chef){
                lister_tout(racine,reponse,BUFFER_SIZE);
                if(strlen(reponse)< 1){
                    snprintf(reponse,BUFFER_SIZE,"Aucune tache a lister");
                }
            }else{
                snprintf(reponse,taille_buffer,"Vous n'avez pas ces privileges");
            }

        }else if(strncmp(cmd,"LISTER",6) == 0){
            lister(racine,nom,reponse,BUFFER_SIZE);
            if(strlen(reponse)< 1){
                    snprintf(reponse,BUFFER_SIZE,"Aucune tache a lister");
            }
        }else if(strncmp(cmd,"STATUT",6) == 0){
            if(strlen(titre) < 1 || strlen(assigne) < 1){
                snprintf(reponse,taille_buffer,"Format incorrect\nSTATUT <Nom tache> <Nouveau Statut>");
            }else{
                if(valider_choix(assigne,statut_valide,taille_tab_statut)){
                    Tache *temp = update_statut(racine,titre,assigne,nom);/*
                    variable assigne joue le role du nouveau statut depuis sscanf
                    ..Ne pas se tro;per..
                    */
                    if(temp != NULL){
                    racine = temp;
                    snprintf(reponse,taille_buffer,"Statut de la tache mis a jour avec succes");
                    sauvegarder_File("ListeTache.txt");
                    }else{
                    snprintf(reponse,taille_buffer,"Erreur lors de la mise a jour de la tache");
                    }
                }else{
                    snprintf(reponse,taille_buffer,"Nouveau statut invalide\nChoisissez entre:\n{TODO,EN_COURS,TERMINE}");
                }
                
            }
        }else{
            snprintf(reponse,taille_buffer,"Choix incorrect\nRe-essayer encore");
            return;
        }
    //}
}

void* gerer_client(void *ag){
    char nom[50] = {0};
    char buffer[BUFFER_SIZE],reponse[BUFFER_SIZE];
    int client_fd = ((ArgTh*)ag)->client_fd;
    int est_chef = ((ArgTh*)ag)->est_chef;
    strncpy(nom,((ArgTh*)ag)->nom,sizeof(nom));
    free(ag);


    while(1){
        memset(buffer,0,BUFFER_SIZE);
        memset(reponse,0,BUFFER_SIZE);
        recv(client_fd,buffer,BUFFER_SIZE,0);
        printf(">>>");
        printf("[De client %s]:%s\n",nom,buffer);
        if(strncmp(buffer,"exit",4) == 0){
            pthread_mutex_lock(&mutex_dev);
            racine_dev = enlever_dev_conn(racine_dev,nom);
            pthread_mutex_unlock(&mutex_dev);
            break;
        }
        pthread_mutex_lock(&mutex);
        traiter_commande(buffer,reponse,est_chef,nom);
        pthread_mutex_unlock(&mutex);
        printf(">>");
        send(client_fd,reponse,strlen(reponse),0);
        printf("[Reponse a client %s]: %s\n",nom,reponse);
    }
    printf("Client %d se deconnecte\n",client_fd);
    close(client_fd);
    return NULL;
}
void sauvegarder_racine(Tache *racine,FILE *f){
    if(racine == NULL){
        return;
    }
    sauvegarder_racine(racine->gauche,f);
    fprintf(f,"%s|%s|%s|%s|%s\n",racine->titre,racine->assigne,racine->priorite,racine->statut,racine->date_ajout);
    sauvegarder_racine(racine->droite,f);

}
void sauvegarder_File(char *chemin){
    FILE *f = fopen(chemin,"w");
    if(f == NULL){
        perror("Erreur lors de la creation du fichier\n");
        return;
    }
    sauvegarder_racine(racine,f);
    fclose(f);
    return;
}


void charger_file(char *chemin){
    FILE *f = fopen(chemin,"r");
    if(f == NULL){
        perror("Erreur");
        return;
    }
    char ligne[230] = {0};
    while(fgets(ligne,sizeof(ligne),f) != NULL){
        char date[50] = {0},titre[100] = {0},assigne[50] = {0},priorite[10] = {0},statut[10] = {0};
        sscanf(ligne,"%[^|]|%[^|]|%[^|]|%[^|]|%[^\n]",titre,assigne,priorite,statut,date);
        racine = inserer_tache(racine,titre,assigne,priorite,statut,date);
    }
    fclose(f);
}

ArgTh *connexion_Client(arg *a){
    ArgTh *argument = malloc(sizeof(ArgTh));
    if(argument == NULL){perror("Erreur");return NULL;}
    int client_fd = a->client_fd;
    free(a);
    char buffer[BUFFER_SIZE];
    char buffer_connexion[BUFFER_SIZE];
    int i =1;
    
   while(i == 1){
    memset(buffer,0,sizeof(buffer));
    memset(buffer_connexion,0,sizeof(buffer));
    snprintf(buffer,sizeof(buffer),"Bienvenue dans votre espace de travail\nTapez 'Connexion <Ton nom>' pour vous connecter");
    if(send(client_fd,buffer,strlen(buffer),0) < 0){
        printf("Client %d injoignable",client_fd);
        free(argument);
        break;
    }
    //printf("Bien ici 1\n");
    if(recv(client_fd,buffer_connexion,BUFFER_SIZE,0) < 0){
        printf("Client %d injoignable",client_fd);
        free(argument);
        break;
    }
    //printf("Bien ici 2\n");
        char cmd[17] = {0},nom[50] = {0};
        sscanf(buffer_connexion,"%16s %49s",cmd,nom);
        printf("Cmd: %s et nom: %s\n",cmd,nom);
        if(strncmp(cmd,"Connexion",9) == 0){
            if(strlen(nom) < 1){
                snprintf(buffer,BUFFER_SIZE,"Format incorrect\nConnexion <Ton nom>");
                if(send(client_fd,buffer,strlen(buffer),0) < 0){
                free(argument);
                printf("Client %d injoignable",client_fd);
                return NULL;
            }
            }else{
                strncpy(argument->nom,nom,sizeof(argument->nom));
                argument->nom[sizeof(argument->nom)-1] = '\0';
                if(strncmp(nom,"chef",4) == 0){
                    argument->est_chef = 1;
                }else{
                    argument->est_chef = 0;
                }
                argument->client_fd = client_fd;
                memset(buffer_connexion,0,BUFFER_SIZE);
                memset(cmd,0,17);
                memset(nom,0,50);

                if(racine_dev == NULL){
                    pthread_mutex_lock(&mutex_dev);
                    racine_dev = ajouter_dev_connect(racine_dev,argument->nom);
                    pthread_mutex_unlock(&mutex_dev);
                        if(racine_dev == NULL){
                            printf("Une erreur s'est produite");
                            return NULL;
                        }
                        snprintf(buffer,BUFFER_SIZE,"SUCCES");
                        if(send(client_fd,buffer,strlen(buffer),0) < 0){
                            free(argument);
                            printf("Client %d injoignable",client_fd);
                            return NULL;
                        }
                        i = 0;
                }else{
                    pthread_mutex_lock(&mutex_dev);
                    if(chercher_dev_co(racine_dev,argument->nom) != NULL){
                        snprintf(buffer,BUFFER_SIZE,"Erreur,Deja connectee");
                        if(send(client_fd,buffer,strlen(buffer),0) < 0){
                            close(client_fd);
                            free(argument);
                            printf("Client %d injoignable",client_fd);
                            return NULL;
                        }
                        close(client_fd);
                        free(argument);
                        pthread_mutex_unlock(&mutex_dev);
                        return NULL;
                    }else{
                        racine_dev = ajouter_dev_connect(racine_dev,argument->nom);
                        if(racine_dev == NULL){
                            printf("Une erreur s'est produite");
                            return NULL;
                        }
                        snprintf(buffer,BUFFER_SIZE,"SUCCES");
                        if(send(client_fd,buffer,strlen(buffer),0) < 0){
                            free(argument);
                            printf("Client %d injoignable",client_fd);
                            return NULL;
                        }
                        i = 0;
                    }
                    pthread_mutex_unlock(&mutex_dev);
                }
                
                
            }
        }else{
            memset(buffer,0,sizeof(buffer));
            snprintf(buffer,BUFFER_SIZE,"Choix invalide");
        }
   }

    
    return argument;
}
void* gestion(void* a){
    pthread_t thread;
    ArgTh *argument = connexion_Client((arg*)a);
    if(argument == NULL)return NULL;
    
        pthread_create(&thread,NULL,gerer_client,argument);
        pthread_detach(thread);
        return NULL;
}

int main(){
    pthread_t thread_arg;
    int socket_fd;
    struct sockaddr_in addr = {0};
    socket_fd = socket(AF_INET,SOCK_STREAM,0);
    if(socket_fd < 0){perror("Erreur");return -1;}
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(PORT);

    if(bind(socket_fd,(struct sockaddr*)&addr,sizeof(addr)) < 0){
        printf("Erreur lors du bind\n");
        return -1;
    }
    charger_file("ListeTache.txt");
    printf("Chargement terminer\n");
    listen(socket_fd,6);
    printf("Serveur pret en ecoute\n");
    while(1){
    int client_fd = accept(socket_fd,NULL,NULL);
    if(client_fd < 0){printf("Erreur lors de l'acceptation client\n");return -1;}
    printf("Client %i connectee\n",client_fd);
    arg *a = malloc(sizeof(arg));
    if(a == NULL){perror("Erreur");return -1;}
    a->client_fd = client_fd;
    
    pthread_create(&thread_arg,NULL,gestion,a);
    pthread_detach(thread_arg);
    }
    close(socket_fd);
}
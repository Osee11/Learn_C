#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int server_fd;
char buffer[BUFFER_SIZE];

void afficher_menu(){
    printf("Que voulez vous faire ?\nAJOUTER <titre> <nom_dev> <priorité> → chef seulement\n");
        printf("LISTER →ses propres tâches\nLISTER_TOUT →toutes les tâches (chef seulement)\n");
        printf("STATUT <nom_Tache> <nouveau_statut> →mettre à jour statut\nSUPPRIMER  <nom_Tache> →chef seulement\nexit\n");
}

void clean_screen(){
    system("clear");
}

void make_Pause(){
    printf("Appuyer sur entree pour continuer");
    while(getchar() != '\n');
    //getchar;
}
void traiter_boucle(){

        memset(buffer,0,BUFFER_SIZE);
        //printf(">>");
        do{
            printf(">>");
            fflush(stdout);
            fgets(buffer,sizeof(buffer),stdin);
            //buffer[strcspn(buffer, "\n")] = '\0';
            
        }while(buffer[0] == '\n');
        buffer[strcspn(buffer,"\n")] = '\0';
        ssize_t envoi = send(server_fd,buffer,strlen(buffer),0);
        //printf("%s\n",buffer);
        if(strncmp(buffer,"exit",4) == 0){
            return;
        }
        if(envoi < 0)return;
        memset(buffer,0,BUFFER_SIZE);
        printf(">>>");
        ssize_t receive = recv(server_fd,buffer,sizeof(buffer),0);
        if(receive < 0)return;
        printf("%s\n",buffer);
}

int main(){
    
    struct sockaddr_in adrr = {0};
    server_fd = socket(AF_INET,SOCK_STREAM,0);
    if(server_fd < 0){printf("Erreur\n");return -1;}
    adrr.sin_family = AF_INET;
    adrr.sin_port = htons(PORT);
    inet_pton(AF_INET,"127.0.0.1",&adrr.sin_addr);

    int connec = connect(server_fd,(struct sockaddr*)&adrr,sizeof(adrr));
    if(connec < 0){printf("Erreur\n");return -1;}

        while(strncmp(buffer,"SUCCES",6) != 0){
        memset(buffer,0,BUFFER_SIZE);
          recv(server_fd,buffer,sizeof(buffer),0);
        printf("%s\n",buffer);
        if(strncmp(buffer,"SUCCES",6) == 0)break;
        if(strcmp(buffer,"Erreur,Deja connectee") == 0){close(server_fd);return -1;}
        char buffer_connexion_nom[100];
        memset(buffer_connexion_nom,0,sizeof(buffer_connexion_nom));
        fgets(buffer_connexion_nom,sizeof(buffer_connexion_nom),stdin);
        buffer_connexion_nom[strcspn(buffer_connexion_nom,"\n")] = '\0';
        ssize_t envoi = send(server_fd,buffer_connexion_nom,sizeof(buffer_connexion_nom),0);
        if(envoi < 0){printf("Serveur inaccessible\n");return -1;}
        }

        while(1){
            sleep(1);
            clean_screen();
        afficher_menu();
        //make_Pause();
        traiter_boucle();
        if(strncmp(buffer,"exit",4) == 0){
            break;
        }
        make_Pause();
        //sleep(1);
        clean_screen();
        }
    
    printf("Deconnexion en cours\n");
    close(server_fd);
    return 0;

}
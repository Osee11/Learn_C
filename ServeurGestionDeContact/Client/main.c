#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int socket_fd;
    struct sockaddr_in adresse_serveur;
    char buffer[BUFFER_SIZE];

    // TODO : socket(), inet_pton(), connect() (comme avant)
    socket_fd = socket(AF_INET,SOCK_STREAM,0);
    adresse_serveur.sin_family = AF_INET;
    inet_pton(AF_INET,"127.0.0.1",&adresse_serveur.sin_addr);
    adresse_serveur.sin_port = htons(PORT);

    int conn = connect(socket_fd,(struct sockaddr*)&adresse_serveur,sizeof(adresse_serveur));
    if(conn < 0){
        perror("Erreur de connexion");
        return -1;
    }
    printf("Connexion effectuee au serveur\n");

    printf("=== Gestionnaire de contacts ===\n");
    printf("Commandes : AJOUTER <nom> <tel> | CHERCHER <nom> | LISTER | SUPPRIMER <nom> | exit\n");

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        printf("> ");

        // TODO : fgets()
        fgets(buffer,BUFFER_SIZE,stdin);

        // TODO : send()
        ssize_t sender = send(socket_fd,buffer,strlen(buffer),0);
        if(sender == -1){printf("Envoi impossible\n");}

        // TODO : vérifier si "exit" → break
        if(strncmp(buffer,"exit",4) == 0){
            printf("Arret en cours\n");
            break;
        }

        memset(buffer, 0, BUFFER_SIZE);

        // TODO : recv() → si <= 0 : break
        ssize_t recver = recv(socket_fd,buffer,BUFFER_SIZE,0);

        printf("> Serveur : %s\n", buffer);
    }

    // TODO : close()

    return 0;
}
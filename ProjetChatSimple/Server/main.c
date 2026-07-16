#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int serveur_fd, client_fd;
    struct sockaddr_in adresse;
    char buffer[BUFFER_SIZE];

    // ÉTAPE 1 : Créer, bind, listen (comme avant)
    // TODO ...
    serveur_fd = socket(AF_INET,SOCK_STREAM,0);
    adresse.sin_family = AF_INET;
    adresse.sin_addr.s_addr = INADDR_ANY;
    adresse.sin_port = htons(PORT);
    if(bind(serveur_fd,(struct sockaddr*)&adresse,sizeof(adresse)) < 0){
        perror("Erreur d'adressage");
        return -1;
    }
    listen(serveur_fd,5);

    printf("Serveur en attente...\n");

    // ÉTAPE 2 : Accepter un client
    // TODO : client_fd = accept(...)
    client_fd = accept(serveur_fd,NULL,NULL);

    printf("Client connecté !\n");

    // ÉTAPE 3 : Boucle de chat
    while (1) {
        // TODO : vider le buffer (memset)
        memset(buffer,0,BUFFER_SIZE);
        
        // TODO : recv() — lire le message du client
        ssize_t repnse = recv(client_fd,buffer,BUFFER_SIZE,0);
        // → si recv() retourne <= 0 : client déconnecté, break
        if(repnse <=0){
            perror("Client deconnectee");
            break;
        }
        printf("> ");
        printf("Client : %s\n", buffer);

        // TODO : vérifier si buffer == "exit" → break
        // (utiliser strncmp)
        if(strncmp(buffer,"exit",4) == 0){
            printf("Arret demandee\n");
            break;
        }

        // TODO : lire la réponse du serveur (fgets sur stdin)
        fgets(buffer,BUFFER_SIZE,stdin);
        
        // TODO : send() — envoyer la réponse au client
        send(client_fd,buffer,strlen(buffer),0);
    }

    // ÉTAPE 4 : Fermer
    // TODO : close(client_fd) + close(serveur_fd)
    close(client_fd);
    close(serveur_fd);

    return 0;
}
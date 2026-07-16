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

    // ÉTAPE 1 : Créer le socket + connect (comme avant)
    // TODO ...
    socket_fd = socket(AF_INET,SOCK_STREAM,0);
    if(socket_fd < 0){
        perror("Erreur socket");
        return -1;
    }
    adresse_serveur.sin_family = AF_INET;
    adresse_serveur.sin_port = htons(PORT);
    inet_pton(AF_INET,"127.0.0.1",&adresse_serveur.sin_addr.s_addr);
   
    int connec = connect(socket_fd,(struct sockaddr*)&adresse_serveur,sizeof(adresse_serveur));
    if(connec < 0){
        perror("Connexion impossible");
        return -1;
    }

    printf("Connecté au serveur !\n");
    printf("Envoyez un mot au serveur\n");
    // ÉTAPE 2 : Boucle de chat
    while (1) {
        // TODO : vider le buffer (memset)
        memset(buffer,0,BUFFER_SIZE);
        // TODO : lire le message à envoyer (fgets sur stdin)
        
        fgets(buffer,BUFFER_SIZE,stdin);
    
        
        // TODO : send() — envoyer au serveur
        send(socket_fd,buffer,strlen(buffer),0);

        // TODO : vérifier si buffer == "exit" → break
        if(strncmp(buffer,"exit",4) == 0){
            printf("Arrêt en cours\n");
            break;
        }
        // TODO : vider le buffer
        memset(buffer,0,BUFFER_SIZE);
        // TODO : recv() — lire la réponse du serveur
        ssize_t repnse = recv(socket_fd,buffer,BUFFER_SIZE,0);
        if(repnse <= 0){
            perror("Serveur ne repond pas");
            break;
        }
        // → si recv() retourne <= 0 : serveur déconnecté, break

        printf("> Serveur : %s\n", buffer);
    }

    // ÉTAPE 3 : Fermer
    // TODO : close(socket_fd)
    close(socket_fd);

    return 0;
}
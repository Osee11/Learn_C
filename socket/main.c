/*
Client                          Serveur
------                          -------
socket()                        socket()
                                bind()
                                listen()
connect()  ──── connexion ────► accept()
send()     ──── "Bonjour" ────► recv()
recv()     ◄─── réponse  ─────  send()
close()                         close()
*/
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

    // ÉTAPE 1 : Créer le socket
    // TODO : socket(AF_INET, SOCK_STREAM, 0)
    serveur_fd = socket(AF_INET,SOCK_STREAM,0);
    // → retourne un entier (descripteur)
    // → vérifier si == -1 (erreur)
    if(serveur_fd == -1){
        return-1;
    }

    // ÉTAPE 2 : Attacher au port
    // TODO : remplir adresse (sin_family, sin_addr, sin_port)
    adresse.sin_family = AF_INET;
    adresse.sin_addr.s_addr = INADDR_ANY;
    adresse.sin_port = htons(PORT);
    // TODO : bind(serveur_fd, ...)
    if(bind(serveur_fd,(struct sockaddr *)&adresse,sizeof(adresse)) == -1){
        return -1;
    }

    // ÉTAPE 3 : Se mettre en écoute
    // TODO : listen(serveur_fd, 5)
    listen(serveur_fd,5);
    // → le 5 = nombre max de clients en attente

    printf("Serveur en écoute sur le port %d...\n", PORT);

    // ÉTAPE 4 : Accepter un client
    // TODO : accept(serveur_fd, NULL, NULL)
    client_fd = accept(serveur_fd,NULL,NULL);
    // → retourne client_fd (nouveau descripteur pour CE client)

    // ÉTAPE 5 : Lire le message du client
    // TODO : recv(client_fd, buffer, BUFFER_SIZE, 0)
    recv(client_fd,buffer,BUFFER_SIZE,0);
    printf("Message reçu : %s\n", buffer);

    // ÉTAPE 6 : Répondre au client
    char *reponse = "Bonjour client, message bien reçu !";
    // TODO : send(client_fd, reponse, strlen(reponse), 0)
    send(client_fd,reponse,strlen(reponse),0);

    // ÉTAPE 7 : Fermer les connexions
    // TODO : close(client_fd)
    close(client_fd);
    // TODO : close(serveur_fd)
    close(serveur_fd);

    return 0;
}
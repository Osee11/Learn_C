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
    int socket_fd;
    struct sockaddr_in adresse_serveur;
    char buffer[BUFFER_SIZE];

    // ÉTAPE 1 : Créer le socket
    // TODO : socket(AF_INET, SOCK_STREAM, 0)
    socket_fd = socket(AF_INET,SOCK_STREAM,0);
    // → vérifier si == -1
    if(socket_fd == -1){
        perror("Erreur socket");
        return -1;
    }

    // ÉTAPE 2 : Préparer l'adresse du serveur
    // TODO : remplir adresse_serveur
    // → sin_family = AF_INET
    // → sin_port   = htons(PORT)
    // → sin_addr   : utiliser inet_pton() pour convertir "127.0.0.1"
    //   inet_pton(AF_INET, "127.0.0.1", &adresse_serveur.sin_addr)
    adresse_serveur.sin_family = AF_INET;
    adresse_serveur.sin_port = htons(PORT);
    inet_pton(AF_INET,"127.0.0.1",&adresse_serveur.sin_addr);

    // ÉTAPE 3 : Se connecter au serveur
    // TODO : connect(socket_fd, (struct sockaddr *)&adresse_serveur, sizeof(adresse_serveur))
    // → vérifier si == -1
    int conn = connect(socket_fd,(struct sockaddr *)&adresse_serveur,sizeof(adresse_serveur));
    if(conn == -1){
        perror("Erreur de connexion");
        return -1;
    }

    // ÉTAPE 4 : Envoyer un message
    char *message = "Bonjour serveur !";
    // TODO : send(socket_fd, message, strlen(message), 0)
    send(socket_fd,message,strlen(message),0);

    // ÉTAPE 5 : Lire la réponse du serveur
    // TODO : recv(socket_fd, buffer, BUFFER_SIZE, 0)
    recv(socket_fd,buffer,BUFFER_SIZE,0);
    printf("> ");
    printf("Réponse du serveur : %s\n", buffer);

    // ÉTAPE 6 : Fermer
    // TODO : close(socket_fd)
    close(socket_fd);

    return 0;
}
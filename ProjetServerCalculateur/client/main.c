#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFER_SIZE 102
#define PORT 8080

int main(){
    int server_fd;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in adresse_serveur;

    server_fd = socket(AF_INET,SOCK_STREAM,0);
    if(server_fd < 0){
        perror("Erreur");
        return -1;
    }
    adresse_serveur.sin_family = AF_INET;
    adresse_serveur.sin_port = htons(PORT);
    inet_pton(AF_INET,"127.0.0.1",&adresse_serveur.sin_addr);

    int connexion = connect(server_fd,(struct sockaddr*)&adresse_serveur,sizeof(adresse_serveur));
    if(connexion == -1){
        printf("Server non disponible\n");
        return -1;
    }
    printf("Calcultrice\nFaites une operation (NB: Seulement des chiffres par de letres)\n");
    while (1)
    {
        /* code */
        memset(buffer,0,BUFFER_SIZE);
        printf("> ");
        fgets(buffer,BUFFER_SIZE,stdin);
        ssize_t envoi = send(server_fd,buffer,strlen(buffer),0);
        if(envoi < 0){perror("Erreur");break;}
        if(strncmp(buffer,"exit",4) == 0){
            printf("Arret en cours\n");
            break;
        }
        ssize_t rpnse = recv(server_fd,buffer,sizeof(buffer),0);
        if(rpnse < 0){
            perror("Erreur de reception");
            break;
        }
        printf("> Server :%s\n",buffer);
    }
    close(server_fd);
    
}
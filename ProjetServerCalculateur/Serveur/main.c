#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 102

int main(){
    int serveur_fd ,client_fd;
    char buffer[BUFFER_SIZE];
    int resultat;
    struct sockaddr_in adresse;

    serveur_fd = socket(AF_INET,SOCK_STREAM,0);
    if(serveur_fd < 0){
        perror("Erreur socket");
        return -1;
    }
    adresse.sin_family = AF_INET;
    adresse.sin_port = htons(PORT);
    adresse.sin_addr.s_addr = INADDR_ANY;
    if(bind(serveur_fd,(struct sockaddr*)&adresse,sizeof(adresse)) < 0){
        perror("Erreur");
        return -1;
    }
    listen(serveur_fd,5);
    printf("Serveur en attentee\n");
    client_fd = accept(serveur_fd,NULL,NULL);
    if(client_fd < 0){
        perror("Client deconectee");
        return -1;
    }
    printf("client connectee\n");
    while(1){
        memset(buffer,0,BUFFER_SIZE);
        ssize_t repnse = recv(client_fd,buffer,BUFFER_SIZE,0);

        if(repnse == -1){
            perror("Erreur de recption");
            return -1;
        }
        printf("> Client : %s\n",buffer);
        int a;
        char c;
        int b;
        sscanf(buffer,"%d %c %d",&a,&c,&b);
        if(strncmp(buffer,"exit",4) == 0){
            printf("Arret..\n");
            break;
        }
        switch (c)
        {
        case '+':
            /* code */
            resultat = a+b;
            break;
        case '-':
            resultat = a - b;break;
        case '*':
            resultat = a*b;break;
        case '/':
        if(b == 0){
            memset(buffer,0,BUFFER_SIZE);
            snprintf(buffer,BUFFER_SIZE,"DIVISION PAR ZERO IMPOSSIBLE");
            break;
        }else{
            resultat = a/b;break;
        }
        
        default:
        resultat = 0;
            break;
        }
        /*if(strlen(buffer) > 0){
            send(client_fd,buffer,strlen(buffer),0);
        }else{*/
            snprintf(buffer,BUFFER_SIZE,"Resultat : %d",resultat);
            send(client_fd,buffer,strlen(buffer),0);
        //}
        
    }
    close(client_fd);
    close(serveur_fd);

}
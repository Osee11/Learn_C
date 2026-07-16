#include "header.h"
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <string.h>

void menu(){
    printf("AJOUTER <nom> <prix> <quantite>\n");
    printf("VENDRE  <nom> <quantite>\n");
    printf("ENLEVER <nom_produit>\n");
    printf("STOCK\n");                     
    printf("RECETTE\n");
    printf("RAPPORT\n");       
    printf("exit\n");
}
void effacer_ecran(){
        system("clear");
}

void traiter_cmd(char *buffer,Produits **head,ventes **racine,recette *r){
    char cmd[16] = {0},arg1[50]={0},arg2[10] = {0},arg3[10] = {0};
    int scan = sscanf(buffer,"%15s %49s %9s %9s",cmd,arg1,arg2,arg3);
     if(strncmp(cmd,"AJOUTER",7) == 0){
        if(arg1[0] == '\0'|| arg2[0] == '\0' || arg3[0] == '\0'){
            printf("Arguments insuffisant\n");
            return;
        }else{
            char *fin = NULL;
            char *fin2 = NULL;
            int prix = strtol(arg2,&fin,10),quantite = strtol(arg3,&fin2,10);
            if(fin == arg2 || fin2 == arg3 || *fin != '\0' || *fin2 != '\0'){
                printf("Saisie invalide\n");
                return;
            }
            Produits *h = ajouter_produits(*head,arg1,prix,quantite);
            
            
            if(h != NULL){
                *head = h;
                printf("head nom %s\n",(*head)->nom);
                sauvegarder_produits(*head,"produits.txt");
                printf("Success\n");
                return;
            }else{
                printf("Une erreur s'est produite\n");
                return;
            }
        }
    }else if(strncmp(cmd,"VENDRE",6) == 0){
        if(strlen(arg1) < 1 || strlen(arg2) < 1){
            printf("Arguments insuffisant\n");
            return;
        }else{
            char *fin = NULL;
            int quantite = strtol(arg2,&fin,10);
            if(fin == arg2 || *fin != '\0' || *fin != '\0'){
                printf("Saisie invalide\n");
                return;
            }
            Produits *v = vendre_un_produits(*head,racine,r,arg1,quantite);
            if(v == NULL){
                printf("Une erreur s'est produite\n");
                return;
            }else{
                *head = v;
                sauvegarder_produits(*head,"produits.txt");
                sauvegarder_recette(r,"recette.txt");
                sauvegarder_Liste_ventes(*racine,"ventes.txt");
                printf("Succes\n");
                return;
            }
        }
    }else if(strncmp(cmd,"ENLEVER",7) == 0){
        if(scan < 2){
            printf("Erreur\nArguments insuffisant\n");
            return;
        }
        *head = enlever_produits_de_vente(*head,arg1);
        sauvegarder_produits(*head,"produits.txt");
    }else if(strncmp(cmd,"STOCK",5) == 0){
        afficher_stocks(*head);
    }else if(strncmp(cmd,"RECETTE",7) == 0){
        printf("La recette s'eleve a: %d\n",r->recette_ttl);
    }else if(strncmp(cmd,"RAPPORT",7) == 0){
        printf("==RAPPORTS\n");
        afficher_rapport(*racine);
    }else if(strncmp(cmd,"exit",4) == 0){
        printf("Arret en cours\n");
        return;
    }else{
        printf("Choix incorrect\n");
        return;
    }
}

int main(){
     Produits *head = NULL;
     ventes *racine = NULL;
     recette *r = malloc(sizeof(recette));
     if(r == NULL){
        perror("Erreur");
        return -1;
     }

     init_recette(r);
     //init_vente(racine);
     charger_recette(r,"recette.txt");
     head = charger_produits(head,"produits.txt");
     racine = charger_Liste_ventes(racine,"ventes.txt");
     printf("Chargement terminee\n");
     printf("Bienvenue dans votre logiciel de gestion personnalisée\n");
     if(head == NULL)printf("dans Head toujours null\n");

     while(1){
        char buffer[200] = {0};
        menu();
        printf(">>");
        fgets(buffer,sizeof(buffer),stdin);
        printf(">>");
        traiter_cmd(buffer,&head,&racine,r);
        if(strncmp(buffer,"exit",4) == 0){
            break;
        }
     }
     free(r);
     while(head != NULL){
        Produits *next = head->next;
        free(head);
        head = next;
     }
     while(racine != NULL){
        ventes *next = racine->next;
        free(racine);
        racine = next;
     }
     printf("Liberation memoire fini\n");

    return 0;
}


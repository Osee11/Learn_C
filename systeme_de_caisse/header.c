#include "header.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>





void initProduit(Produits *p){
    memset(p->nom,0,sizeof(p->nom));
    p->prix = 0;
    p->stock = 0;
    p->next = NULL;
}
void init_recette(recette *r){
        r->recette_ttl = 0;
}

void init_vente(ventes *racine){
    memset(racine->nom_produits,0,sizeof(racine->nom_produits));
    racine->prix_unitaire = 0;
    racine->quantitee = 0;
    racine->np = 0;
    memset(racine->date,0,sizeof(racine->date));
    racine->next = NULL;
}
ventes* enregistrer_ventes(char *nom_produit,int prix,int quantite,char* date){
    ventes *v = malloc(sizeof(ventes));
    if(v == NULL){
        perror("Erreur");
        return NULL;
    }
    //initProduit(p);
    init_vente(v);
    strncpy(v->nom_produits,nom_produit,sizeof(v->nom_produits));
    v->nom_produits[sizeof(v->nom_produits) -1] = '\0';
    v->prix_unitaire = prix;
    v->quantitee = quantite;
    v->np = v->quantitee * v->prix_unitaire;
    strncpy(v->date,date,sizeof(v->date));
    v->date[sizeof(v->date) -1] = '\0';
    return v;
}
ventes *ajouter_ventes(ventes *racine,char *nom_produit,int prix,int quantite,char* date){
    ventes *v = enregistrer_ventes(nom_produit,prix,quantite,date);
    if (v == NULL){
        printf("Erreur\n");
        return racine;
    }
    if(racine == NULL){
        racine = v;
        return racine;
    }else{
        ventes *next = racine;
        while(next->next != NULL){
            next = next->next;
        }
        next->next = v;
        return racine;
    }
}
Produits* definir_produit(char *nom_produit,int prix,int stock){
    Produits *p = malloc(sizeof(Produits));
    if(p == NULL){
        perror("Erreur");
        return NULL;
    }
    initProduit(p);
    strncpy(p->nom,nom_produit,sizeof(p->nom));
    p->nom[sizeof(p->nom) -1] = '\0';
    p->prix = prix;
    p->stock = stock;
    return p;
}

Produits *ajouter_produits(Produits *head,char *nom_produit,int prix,int stock){
    Produits *p = definir_produit(nom_produit,prix,stock);
    if (p == NULL){
        printf("Erreur\n");
        return head;
    }
    if(head == NULL){
        head = p;
        return head;
    }else{
        Produits *next = head;
        while(next->next != NULL){
            if(strcmp(nom_produit,next->nom) == 0){
                printf("==[Reapprovisionner %s]==\n:Mise a jour du prix et du stock en cours..\n",nom_produit);
                next->stock+=stock;
                next->prix = prix;
                free(p);
                printf("==Fin==\n");
                return head;
            }
            next = next->next;
        }
        if(strcmp(nom_produit,next->nom) == 0){
                printf("==[Reapprovisionner %s]==\n:Mise a jour du prix et du stock en cours..\n",nom_produit);
                next->stock+=stock;
                next->prix = prix;
                free(p);
                printf("==Fin==\n");
                return head;
            }
        next->next = p;
        return head;
    }
}
Produits *enlever_produits_de_vente(Produits *head,char *nom){
    if(head == NULL)return NULL;
    

    if(strcmp(nom,head->nom) == 0){
        if(head->next == NULL){
            free(head);
            printf("Succes\n");
            return NULL;
        }else{
            Produits *next = head->next;
            free(head);
            head = next;
            printf("Succes\n");
            return head;
        }
    }else{
        Produits *tmp = head;
        Produits *next = tmp->next;

        while(next != NULL){
            if(strcmp(nom,next->nom) == 0){
                Produits *n = next->next;
                free(next);
                tmp->next = n;
                printf("Succes\n");
                return head;
            }else{
                tmp = next;
                next = next->next;
            }
            if(next == NULL){
                break;
            }
        }
    }
    printf("%s introuvable\n",nom);
    return head;
}


Produits *vendre_un_produits(Produits *head,ventes **racine,recette *r,char *nom,int nbr_vente){
    time_t t = time(NULL);
    struct tm *maintenant = localtime(&t);
    char date[50] = {0};
    strftime(date, sizeof(date), "%d/%m/%Y %H:%M", maintenant);
    for(Produits *p = head;p != NULL;p = p->next){
        if(strcmp(nom,p->nom) == 0){
            printf("[%s]Stock disponible: %d",nom,p->stock);
            if(p->stock == 0){
                printf("Stock vide,Vente impossible\n");
                return NULL;
            }else{
                /*char nbr[10] = {0};
                printf("Combien vous voulez vendre ?\n");
                fgets(nbr,sizeof(nbr),stdin);
                
                int nbr_vente = strtol(nbr,NULL,10);*/
                if(p->stock < nbr_vente){
                    printf("Stock insuffisant\n");
                    return NULL;
                }else{
                    p->stock-=nbr_vente;
                    ventes *v = ajouter_ventes(*racine,p->nom,p->prix,nbr_vente,date);
                    if(v == NULL){
                        //printf("Une erreur s'est produite\n");
                        return NULL;
                    }
                    *racine = v;
                    printf("Racine tete %s\n",(*racine)->nom_produits);
                    r->recette_ttl+=(nbr_vente * p->prix);
                    printf("%d de %s vendu avec success..\n",nbr_vente,p->nom);
                    return head;
                }
            }
        }
    }
    printf("%s n'existe pas dans vos produits\n",nom);
    return NULL;
}


void afficher_stocks(Produits *head){
    if(head == NULL){
        printf("Aucun stock disponible\n");
        return;
    }
    Produits *tmp = head;
    printf("Voici la liste des produits\n");
    while(tmp != NULL){
        printf("Nom: %s\nPrix: %d\nStock dispo: %d\n",tmp->nom,tmp->prix,tmp->stock);
        tmp = tmp->next;
    }
    return;
}
int recette_total(recette *r){
    if(r == NULL)return 0;
    return r->recette_ttl;
}
Produits* charger_produits(Produits *head,char *chemin){
    FILE *f = fopen(chemin,"r");
    if(f == NULL)return NULL;
    char ligne[102] = {0};
    while(fgets(ligne,sizeof(ligne),f) != NULL){
        char nom[50] = {0};
        int prix,stock;
        sscanf(ligne,"%[^|]|%d|%d",nom,&prix,&stock);
        printf("%s %d %d\n",nom,prix,stock);
        head = ajouter_produits(head,nom,prix,stock);
        printf("Head nom : %s\n",head->nom);
    }
    if(head == NULL)printf("Head toujours null\n");
    fclose(f);
    return head;
}
void charger_recette(recette *r,char *chemin){
    FILE *f = fopen(chemin,"r");
    if(f == NULL){
        printf("Erreur lors de l'ouvertre du fichier\n");
        return;
    }
    char ligne[10];
    fgets(ligne,sizeof(ligne),f);
    int recett = strtol(ligne,NULL,10);
    if(recett){
        r->recette_ttl = recett;
    }else{
        printf("Pas de recette pour le moment\n");
        fclose(f);
        return;
    }
    fclose(f);
    return;
}
ventes* charger_Liste_ventes(ventes *racine,char *chemin){
    FILE *f = fopen(chemin,"r");
    if(f == NULL){
        printf("Erreur lors de l'ouvertre du fichier\n");
        return NULL;
    }
    char ligne[210] = {0};
    while(fgets(ligne,sizeof(ligne),f) != NULL){
        char nom_produits[50] = {0},date[50] = {0};
        int prix_unitaire = 0,quantitee = 0,np = 0;
        sscanf(ligne,"%[^|]|%d|%d|%d|%s",nom_produits,&prix_unitaire,&quantitee,&np,date);
        racine = ajouter_ventes(racine,nom_produits,prix_unitaire,quantitee,date);
    }
    fclose(f);
    return racine;
}
void sauvegarder_Liste_ventes(ventes *racine,char *chemin){
    if(racine == NULL){
        return;
    }
    FILE *f = fopen(chemin,"w");
    if(f == NULL){
        printf("Erreur lors de l'overture fichier\n");
        return;
    }
    ventes *tmp = racine;
    //char buffer[1024] = {0};
    
    while(tmp != NULL){
        fprintf(f,"%s|%d|%d|%d|%s\n",tmp->nom_produits,tmp->prix_unitaire,tmp->quantitee,tmp->np,tmp->date);
        tmp = tmp->next;
    }
    //fprintf(f,"%s",buffer);
    fclose(f);
    return;
}
void sauvegarder_produits(Produits *head,char *chemin){
    if(head == NULL){
        return;
    }
    FILE *f = fopen(chemin,"w");
    if(f == NULL){
        printf("Erreur lors de l'overture fichier\n");
        return;
    }
    Produits *tmp = head;
    //char buffer[1024] = {0};
    
    while(tmp != NULL){
        fprintf(f,"%s|%d|%d\n",tmp->nom,tmp->prix,tmp->stock);
        tmp = tmp->next;
    }
    fclose(f);
    return;
}
void sauvegarder_recette(recette *r,char *chemin){
    FILE *f = fopen(chemin,"w");
    if(f == NULL){
        printf("Erreur lors de l'ecriture du fichier\n");
        return;
    }
    if(r == NULL){
        fclose(f);
        return;
    }
    recette *tmp = r;
    fprintf(f,"%d",tmp->recette_ttl);
    fclose(f);
    return;
}
void afficher_rapport(ventes *racine){
    if(racine == NULL){
        printf("Aucun rapport consultable\n");
        return;
    }
    char date[30] = {0};
    time_t t = time(NULL);
    struct tm *today = localtime(&t);
    strftime(date,sizeof(date),"%d/%m/%Y",today);
    int i = 0;
    ventes *tmp = racine;
    while(tmp != NULL){
        
        if(strncmp(date,tmp->date,10) == 0){
            printf("Nom produits:%s\nPrix:%d\nNet reçu:%d\n",tmp->nom_produits,tmp->prix_unitaire,tmp->np);
            printf("___________\n");
            i++;
        }
        tmp = tmp->next;
    }
    if(i == 0){
        printf("Aucun rapport a afficher aujourd'hui\n");
    }
    if (i != 0){
        printf("==FIN==\n");
    }

}
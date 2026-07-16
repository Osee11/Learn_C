#include "chaine.h"
#include <stdio.h>
#include <stdlib.h>

Node *creerListeChainee(int value){
    Node *new = malloc(sizeof(Node));
    if (new == NULL)
    {
        printf("Erreur\n");
        return NULL;
    }
    new->data = value;
    new->next = NULL;
    return new;
    
}
void afficherListe(Node *head){//gcc main.c chaine.c -o m
    Node *actuelle = head;

    printf("Liste\n");
    while (actuelle != NULL)
    {
        printf("%d ",actuelle->data);
        if (actuelle->next != NULL)
        {
            printf("->");
        }
        
        actuelle = actuelle->next;
    }
    printf("\n");
    
}
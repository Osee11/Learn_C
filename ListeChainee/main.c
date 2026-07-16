#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int head;
    struct Node *next;
}Node;

Node *creerListeChaine(int value);
void afficherListeChaine(Node *node);

int main(){
    Node *liste1 = creerListeChaine(20);
    Node *liste2 = creerListeChaine(55);
    Node *liste3 = creerListeChaine(28);

    liste1->next = liste2;
    liste2->next = liste3;
    afficherListeChaine(liste1);

    free(liste3);
    free(liste2);
    free(liste1);
}
Node *creerListeChaine(int value){
    Node *nouveau = malloc(sizeof(Node));
    if (nouveau == NULL)
    {
        printf("Erreur\n");
        return NULL;
    }
    nouveau->head = value;
    nouveau->next = NULL;

    return nouveau;
}
void afficherListeChaine(Node *node){
    
    Node *actuelle = node;

    printf("Liste\n");
    while (actuelle != NULL)
    {
        printf("%d",actuelle->head);
        if (actuelle->next != NULL)
        {
            printf("->");
        }
        
        actuelle = actuelle->next;
    }
    printf("\n");

    
    
    
}

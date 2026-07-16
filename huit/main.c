#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int data;
    struct Node *next;
}Node;

Node *creerListe(int value){
    Node *node = malloc(sizeof(Node));
    if (node == NULL)
    {
        printf("Erreur\n");
        return NULL;
    }
    node->data = value;
    node->next = NULL;

    return node;
}
void AfficherListe(Node *node){
    Node *n = node;

    printf("Liste\n");

    while (n !=NULL)
    {
        printf("%d->",n->data);
        n = n->next;
        
    }  
    printf("\n");
}
Node *insererAuDebut(Node **head,int value){
    Node *nouveau = creerListe(value);
    nouveau->next = *head;
    *head = nouveau;
    return nouveau;
}
void lier(Node *n1,Node *n2){
    n1->next = n2;
}
int main(){
    Node *un = creerListe(25);
    Node *deux = creerListe(56);
    Node *trois = creerListe(9);
    Node *quatre = creerListe(10);

    lier(un,deux);
    lier(deux,trois);
    lier(trois,quatre);
    AfficherListe(un);
    Node *debut = insererAuDebut(&un,99);
    AfficherListe(debut);
} 
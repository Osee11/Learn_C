#ifndef CHAINE_H
#define CHAINE_H

typedef struct Node{
    int data;
    struct Node *next;
    
}Node;

Node *creerListeChainee(int value);
void afficherListe(Node *head);
#endif
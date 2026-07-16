#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int value;
    struct Node *next;
}Node;

Node *creerListe(int value){
    Node *node = malloc(sizeof(Node));
    node->value = value;
    node->next = NULL;
    return node;
}
void afficherListe(Node *node){
    Node *current = node;

    printf("Apercu de la chaine\n");
    while (current != NULL)
    {
        printf("%d",current->value);
        if (current->next != NULL)
        {
            printf("->");
        }
        current = current->next;
        
    }
    printf("\n\tfin\t\n");
    
}

int main(){
    Node *un = creerListe(15);
    Node *deux = creerListe(2);
    Node *trois = creerListe(6);
    Node *quatre = creerListe(17);
    Node *cinq = creerListe(175);

    /*un->value = 15;
    deux->value = 2;
    trois->value = 6;
    quatre->value = 17;
    cinq->value = 175;*/

    un->next = deux;
    deux->next = trois;
    trois->next = quatre;
    quatre->next = cinq;

    afficherListe(un);
}
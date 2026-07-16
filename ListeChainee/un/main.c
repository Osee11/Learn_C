#include "chaine.h"
#include <stdio.h>
#include <stdlib.h>


int main(){
    
   Node *n = creerListeChainee(50);
   Node *n2 = creerListeChainee(75);
   Node *n3 = creerListeChainee(68);
   Node *n4 = creerListeChainee(56);

   n->next= n2;
   n2->next = n3;
   n3->next = n4;
   afficherListe(n);
   printf("\n\t\tfin\t\t\n");
   free(n3);
   free(n2);
   free(n);

}

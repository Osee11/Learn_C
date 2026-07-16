#include <stdio.h>
#include <stdlib.h>

/*
gcc main.c -o m
./m
*/
typedef struct Node {
    int data;
    struct Node *next;
} Node;

// Prototypes des fonctions à implémenter
Node* creerNoeud(int valeur);
void afficherListe(Node *head);
void libererListe(Node *head);

// EXERCICE 1: Insertion avec retour de valeur
Node* insererDebutSimple(Node *head, int valeur);

// EXERCICE 2: Insertion avec double pointeur
void insererDebutDouble(Node **head, int valeur);

// EXERCICE 3: Insertion en fin avec retour
Node* insererFinSimple(Node *head, int valeur);

// EXERCICE 4: Insertion en fin avec double pointeur
void insererFinDouble(Node **head, int valeur);

// EXERCICE 5: Suppression avec retour
Node* supprimerDebutSimple(Node *head);

// EXERCICE 6: Suppression avec double pointeur
void supprimerDebutDouble(Node **head);

// EXERCICE 7: Recherche avec double pointeur
int rechercherValeur(Node **head, int valeur);

// EXERCICE 8: Inversion de liste (challenge)
void inverserListe(Node **head);

int main() {
    printf("=== EXERCICES SUR LES POINTEURS ET LISTES CHAINEES ===\n\n");
    
    // TEST EXERCICE 1
    printf("1. Insertion debut (simple pointeur):\n");
    Node *liste1 = NULL;
    printf("Liste vide -> ");
    afficherListe(liste1);
    
    // À TOI: Compléter ces appels en utilisant la bonne syntaxe
    // (Utiliser insererDebutSimple et réaffecter à liste1)
    liste1 = insererDebutSimple(liste1, 10);  // Compléter
    liste1 = insererDebutSimple(liste1, 20);  // Compléter
    liste1 = insererDebutSimple(liste1, 30);  // Compléter
    
    printf("Après insertions -> ");
    afficherListe(liste1);
    printf("\n");
    
    // TEST EXERCICE 2
    printf("2. Insertion debut (double pointeur):\n");
    Node *liste2 = NULL;
    printf("Liste vide -> ");
    afficherListe(liste2);
    
    // À TOI: Compléter ces appels
    insererDebutDouble(&liste2, 100);  // Compléter
    insererDebutDouble(&liste2, 200);  // Compléter
    insererDebutDouble(&liste2, 300);  // Compléter
    
    printf("Après insertions -> ");
    afficherListe(liste2);
    printf("\n");
    
    // TEST EXERCICE 3 & 4
    printf("3-4. Insertion en fin:\n");
    Node *liste3 = NULL;
    
    // Test insertion fin simple
    liste3 = insererFinSimple(liste3, 1);  // Compléter
    liste3 = insererFinSimple(liste3, 2);  // Compléter
    
    // Test insertion fin double
    insererFinDouble(&liste3, 3);  // Compléter
    
    printf("Liste après insertions en fin -> ");
    afficherListe(liste3);
    printf("\n");
    
    // TEST EXERCICE 5 & 6
    printf("5-6. Suppression debut:\n");
    
    // Suppression avec retour
    liste1 = supprimerDebutSimple(liste1);  // Compléter
    printf("Liste1 après suppression (simple) -> ");
    afficherListe(liste1);
    
    // Suppression avec double pointeur
    supprimerDebutDouble(&liste2);  // Compléter
    printf("Liste2 après suppression (double) -> ");
    afficherListe(liste2);
    printf("\n");
    
    // TEST EXERCICE 7
    printf("7. Recherche de valeur:\n");
    
    // À TOI: Tester la recherche
    int resultat = rechercherValeur(&liste1, 20);  // Compléter
    printf("Recherche de 20 dans liste1: %s\n", 
           resultat ? "Trouvé" : "Non trouvé");
    
    resultat = rechercherValeur(&liste1, 999);  // Compléter
    printf("Recherche de 999 dans liste1: %s\n", 
           resultat ? "Trouvé" : "Non trouvé");
    printf("\n");
    
    // TEST EXERCICE 8
    printf("8. Inversion de liste (challenge):\n");
    printf("Liste3 avant inversion -> ");
    afficherListe(liste3);
    
    inverserListe(&liste3);  // Compléter
    
    printf("Liste3 après inversion -> ");
    afficherListe(liste3);
    printf("\n");
    
    // Nettoyage
    printf("Liberation des listes...\n");
    libererListe(liste1);
    libererListe(liste2);
    libererListe(liste3);
    
    printf("\n=== FIN DES EXERCICES ===\n");
    return 0;
}

// ------------------------------------------------------------
// IMPLEMENTATION DES FONCTIONS (À COMPLÉTER PAR TOI)
// ------------------------------------------------------------

// Fonction de base (déjà fournie)
Node* creerNoeud(int valeur) {
    Node *nouveau = (Node*)malloc(sizeof(Node));
    if (nouveau == NULL) {
        printf("Erreur d'allocation mémoire\n");
        exit(1);
    }
    nouveau->data = valeur;
    nouveau->next = NULL;
    return nouveau;
}

// Fonction de base (déjà fournie)
void afficherListe(Node *head) {
    Node *courant = head;
    printf("[");
    while (courant != NULL) {
        printf("%d", courant->data);
        if (courant->next != NULL) {
            printf(" -> ");
        }
        courant = courant->next;
    }
    printf("]\n");
}

// Fonction de base (déjà fournie)
void libererListe(Node *head) {
    Node *courant = head;
    while (courant != NULL) {
        Node *temp = courant;
        courant = courant->next;
        free(temp);
    }
}

// EXERCICE 1: Insertion au début avec retour de valeur
Node* insererDebutSimple(Node *head, int valeur) {
    // À COMPLÉTER: Créer un nouveau nœud et l'insérer au début
    // Retourner la nouvelle tête de liste
    Node *nouveau = creerNoeud(valeur);
    nouveau->next = head;
    head = nouveau;
    return head;
}

// EXERCICE 2: Insertion au début avec double pointeur
void insererDebutDouble(Node **head, int valeur) {
    // À COMPLÉTER: Même opération mais en modifiant *head directement
   Node *nouveau = creerNoeud(valeur);
   nouveau->next = *head;
   *head = nouveau;

}

// EXERCICE 3: Insertion à la fin avec retour de valeur
Node* insererFinSimple(Node *head, int valeur) {
    // À COMPLÉTER: Parcourir jusqu'à la fin et insérer
    // Gérer le cas liste vide
    if (head == NULL)
    {
        head = creerNoeud(valeur);
        return head;
    }else{
        Node *courant = head;
    while (courant->next != NULL)
    {
        courant = courant->next;
    }
    if (courant->next == NULL)
    {
        Node *nouveau = creerNoeud(valeur);
        courant->next = nouveau;
        return head; //ou nouveau ?
    }
    }
}

// EXERCICE 4: Insertion à la fin avec double pointeur
void insererFinDouble(Node **head, int valeur) {
    // À COMPLÉTER: Parcourir avec double pointeur
    // Plus délicat: besoin de pointeur de pointeur pour parcourir
    if (*head == NULL)
    {
        *head = creerNoeud(valeur);
    }else{
        Node *novo = *head;
        while (novo->next != NULL)
        {
            novo = novo->next;
        }
        if (novo->next == NULL)
        {
            Node *new = creerNoeud(valeur);
            novo->next = new;
        }
        
        
    }
    
}

// EXERCICE 5: Suppression du premier élément avec retour
Node* supprimerDebutSimple(Node *head) {
    // À COMPLÉTER: Supprimer le premier nœud
    // Retourner la nouvelle tête (ou NULL si liste vide)
    // Penser à free() l'ancienne tête
    if (head == NULL)
    {
        return NULL;
    }else
    {
        Node *suivant = head->next;
        free(head);
        return suivant;
    }
}

// EXERCICE 6: Suppression du premier élément avec double pointeur
void supprimerDebutDouble(Node **head) {
    // À COMPLÉTER: Supprimer via double pointeur
    // Modifier *head directement
    if (*head != NULL)
    {
        Node *suivant = *head;
        *head = suivant->next;
        free(suivant);
         
    }
    
}

// EXERCICE 7: Recherche avec double pointeur
int rechercherValeur(Node **head, int valeur) {
    // À COMPLÉTER: Parcourir la liste avec double pointeur
    // Retourner 1 si trouvé, 0 sinon
    // Bonus: essayer avec Node *** pour vraiment comprendre les niveaux!
    if (*head !=NULL)
    {
        Node *contenu = *head;
    while (contenu != NULL)
    {
        
        if (contenu->data == valeur)
        {
            return 1;
        }
        contenu = contenu->next;
    }
    return 0;
    }
}

int rechercherValeurTripleptr(Node ***head,int valeur){
    if (**head == NULL)
    {
       return 0;
    }
     Node *temp = (**head);
        while (temp != NULL)
        {
            if (temp->data == valeur)
            {
                return 1;
            }
            temp = temp->next;
        }
        return 0;
    
}
// EXERCICE 8: Inversion de liste (challenge)
void inverserListe(Node **head) {
    // À COMPLÉTER: Inverser l'ordre de la liste
    // Ex: [1->2->3] devient [3->2->1]
    // Modifier *head pour pointer vers la nouvelle tête

    Node *prev = NULL;
    Node *courant = *head;
    Node *suivant = NULL;

    while (courant != NULL) {
        suivant = courant->next;
        courant->next = prev;
        prev = courant;
        courant = suivant;
    }

    *head = prev;
}
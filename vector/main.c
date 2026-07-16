#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;      // Tableau dynamique
    int taille;     // Nombre d'éléments actuels
    int capacite;   // Capacité totale
} Vector;

// Initialiser
void vector_init(Vector *v) {
    v->data = NULL;
    v->taille = 0;
    v->capacite = 0;
}

// Ajouter un élément (redimensionne si nécessaire)
void vector_push(Vector *v, int valeur) {
    // Si taille >= capacité, doubler la capacité
    // Utilise realloc()
    // À compléter
    if (v->taille >= v->capacite)
    {

        if (v->capacite == 0)
        {
            v->capacite = 1;
        }else{
            v->capacite *=2;
        }
        

        int *nouveau = realloc(v->data,v->capacite * sizeof(int));
        if (nouveau == NULL)
        {
            printf("Erreur");
            return;
        }else{
            v->data = nouveau;
        }
        

        
    }
    v->data[v->taille] = valeur;
    v->taille++;
    
    
}

// Supprimer le dernier élément
int vector_pop(Vector *v) {
    // À compléter
    // Retourne la valeur supprimée
    if (v == NULL || v->taille == 0)
    {
        printf("Erreur");
        return -1;
    }
    int valeurSuppri = v->data[v->taille-1];
    v->taille--;
    
    return valeurSuppri; 
}

// Obtenir un élément à un index
int vector_get(Vector *v, int index) {
    // À compléter
    if (v == NULL || v->taille == 0)
    {
        printf("Erreur\n");
        return -1;
    }else{
        
        if (index >=0 && index < v->taille )
        {
            int value = v->data[index];
            return value;
            
        }else{
            printf("Erreur");
            return -1;
        }
        
    
    
    }
    
}

// Modifier un élément à un index
void vector_set(Vector *v, int index, int valeur){
    // À compléter
    if (v == NULL || v->taille == 0)
    {
        /* code */
        printf("Erreur");
        
        
    }else{
        if (index >=0 && index < v->taille)
        {
            v->data[index] = valeur;
        }else{
            printf("Erreur");
            return;
        }
        
        
    }
    
    
}

// Afficher
void vector_print(Vector *v) {
    printf("[ ");
    for (int i = 0; i < v->taille; i++) {
        printf("%d ", v->data[i]);
    }
    printf("]\n");
    printf("Taille: %d, Capacité: %d\n", v->taille, v->capacite);
}

// Libérer
void vector_free(Vector *v) {
    free(v->data);
    v->data = NULL;
    v->taille = 0;
    v->capacite = 0;
}

int main() {
    Vector v;
    vector_init(&v);
    
    // Ajouter des éléments
    for (int i = 1; i <= 10; i++) {
        vector_push(&v, i * 10);
        vector_print(&v);
    }
    
    // Supprimer
    printf("\nSuppression de %d\n", vector_pop(&v));
    vector_print(&v);
    
    // Modifier
    vector_set(&v, 0, 999);
    vector_print(&v);
    
    // Obtenir
    printf("Élément à l'index 3: %d\n", vector_get(&v, 3));
    
    vector_free(&v);
    return 0;
}
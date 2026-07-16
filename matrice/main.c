#include <stdio.h>
#include <stdlib.h>

// Allouer une matrice
int **creer_matrice(int ligne,int colonnes){
    int **matrice = malloc(ligne * sizeof(int*));
    for(int i = 0;i<ligne;i++){
        matrice[i] = malloc(colonnes*sizeof(int));
    }
    return matrice;
}

// Remplir
void remplir_matrice(int **mat, int lignes, int colonnes) {
    // À compléter
   int value = 1;
   for (size_t i = 0; i < lignes; i++)
   {
    for (size_t j = 0; j < colonnes; j++)
    {
        mat[i][j] = value;
        value++;
    }
    
   }
   
    
}

// Afficher
void afficher_matrice(int **mat, int lignes, int colonnes) {
    // À compléter
    for (size_t i = 0; i < lignes; i++)
    {
        for (size_t j = 0; j < colonnes; j++)
        {
            printf("%d  ",mat[i][j]);
        }
        printf("\n");
        
    }
    
}

// Transposer (créer une nouvelle matrice transposée)

int **transposer(int **mat, int lignes, int colonnes) {
    // À compléter
    int **transp = malloc(colonnes * sizeof(int*));
    if (transp == NULL) return NULL;
    
    for (int i = 0; i < colonnes; i++) {
        transp[i] = malloc(lignes * sizeof(int));
        if (transp[i] == NULL) return NULL;
    }
    //int **transp = malloc(colonnes * sizeof(int*));
    

    for (size_t i = 0; i < lignes; i++)
    {
        for (size_t j = 0; j < colonnes; j++)
        {
            transp[j][i] = mat[i][j];
        }
        
    }
    return transp;
    
    
    
}

void remplir_transposee(int **mat, int lignes, int colonnes){
      int value = 1;
   for (size_t i = 0; i < colonnes; i++)
   {
    for (size_t j = 0; j < lignes; j++)
    {
        mat[i][j] = value;
        value++;
    }
    
   }
}

// Libérer
void liberer_matrice(int **mat, int lignes) {
    for (int i = 0; i < lignes; i++) {
        free(mat[i]);
    }
    free(mat);
}

int main() {
    int lignes = 3, colonnes = 4;
    
    int **matrice = creer_matrice(lignes, colonnes);
    remplir_matrice(matrice, lignes, colonnes);
    
    printf("Matrice originale:\n");
    afficher_matrice(matrice, lignes, colonnes);
    
    int **transposee = transposer(matrice, lignes, colonnes);
    //remplir_transposee(transposee,lignes,colonnes);
    printf("\nMatrice transposée:\n");
    afficher_matrice(transposee, colonnes,lignes);
    
    liberer_matrice(matrice, lignes);
    liberer_matrice(transposee, colonnes);
    
    return 0;
}
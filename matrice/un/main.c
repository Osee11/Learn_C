#include <stdio.h>
#include <stdlib.h>

int **creerMatrice(int ligne,int colonne);
void remplirMatrice(int **matrice,int ligne,int colonne);
void afficherMatrice(int **matrice,int ligne,int colonne);
void libererMatrice(int **matrice,int ligne);

int main(){
    int ligne;
    int colonne;
    printf("\tGenerateur de matrice\t\n");
    printf("Combien de ligne va contenir votre matrice ?\n");
    scanf("%d",&ligne);
    printf("Combien de colonne va contenir votre matrice ?\n");
    scanf("%d",&colonne);
    printf("Creation de la matrice en cours.....\n");
    int **matrice = creerMatrice(ligne,colonne);
    printf("Matrice cree avec succes\nRemplissage de la matrice en cours...\n");
    remplirMatrice(matrice,ligne,colonne);
    printf("Remplissage terminee\nAffichage imminent de la matrice\n");
    afficherMatrice(matrice,ligne,colonne);
    printf("\nLiberation de la memoire alloue en cours...");
    libererMatrice(matrice,ligne);
    printf("\n\tFin\t\n");
}

int **creerMatrice(int ligne,int colonne){
    int **matrice = malloc(ligne * sizeof(int*));
    for (size_t i = 0; i < ligne; i++)
    {
        matrice[i] = malloc(colonne * sizeof(int));
    }
    return matrice;
    
}

void remplirMatrice(int **matrice,int ligne,int colonne){
    int valeur = 1;

    for (size_t i = 0; i < ligne; i++)
    {
        for (size_t j = 0; j < colonne; j++)
        {
            matrice[i][j] = valeur;
            valeur++;
        }
        
        
    }
    
}
void afficherMatrice(int **matrice,int ligne,int colonne){
    for (size_t i = 0; i < ligne; i++)
    {
        for (size_t j = 0; j < colonne; j++)
        {
            printf("  %d  ",matrice[i][j]);
        }
        printf("\n");
        
    }
    
}
void libererMatrice(int **matrice,int ligne){
    for (size_t i = 0; i < ligne; i++)
    {
        free(matrice[i]);
    }
    free(matrice);
    
}
#include <stdio.h>
#include <stdlib.h>

void saisir_notes(float *notes, int n);

float calculer_moyenne(float *notes, int n);

void trouver_extremes(float *notes, int n);

int main() {
    int nombre;
    printf("Combien de notes ? ");
    scanf("%d", &nombre);
    
    // Allouer le tableau
    float *notes = malloc(nombre * sizeof(float));
    if (notes == NULL) {
        printf("Erreur allocation\n");
        return 1;
    }
    
    // Saisir, calculer, afficher
    saisir_notes(notes, nombre);
    
    float moy = calculer_moyenne(notes, nombre);
    printf("Moyenne: %.2f\n", moy);
    
    //float max, min;
    trouver_extremes(notes, nombre);
    
    
    // Libérer
    free(notes);
    return 0;
}

void saisir_notes(float *notes, int n){
    for(int i = 0; i<n; i++){
        printf("Entrez la note %d\n",i+1);
        scanf("%f",&notes[i]);
    }
    printf("\tfin\t");
}

float calculer_moyenne(float *notes, int n){
    //printf("Calcul des moyennes en cours...\n");
    float moy = 0;
    for(int i = 0;i<n;i++){
        moy+=notes[i];
    }
    //printf("fin de calcul!");
    return moy/n;
}

void trouver_extremes(float *notes, int n){
    float max = notes[0];
    float min = notes[0];
    for(int i=0;i<n;i++){
        if (max <notes[i]){
            max = notes[i];

        }
        if (min>notes[i])
        {
            min = notes[i];
        }
        
    }

    
    printf("Max: %.2f, Min: %.2f\n", max, min);
}
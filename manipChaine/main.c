#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Alloue et copie une chaîne
char *copier_chaine(const char *src);
    // À compléter
    // Astuce: utilise strlen() pour la taille


// Alloue et concatène deux chaînes
char *concatener(const char *s1, const char *s2);
    // À compléter


// Inverse une chaîne sur place
void inverser(char *str) {
    // À compléter
    // Utilise deux pointeurs: début et fin
    char *debut = str;
    char *fin = str;


    while (*fin != '\0')
    {
        fin++;
    }
    fin--;

    while (debut<fin)
    {
        int c = *debut;
        *debut = *fin;
        *fin = c;

        debut++;
        fin--;
    }
    
    /*int i = 0;
    while (debut[i] != '\0')
    {
        str[i] = [i];
        i++;
    }
    printf("i = %d\n",i);

    while (s2[i] != '\0')
    {
        conc[i] = s2[i];
        i++;
    }
    return conc;*/
    
}

int main() {
    char cp[30];
    printf("Entrez un mot de votre choix\n");
    scanf("%s",cp);
    char *copie = copier_chaine(cp);
    printf("Copie: %s\n", copie);
    
    char cp1[30];
    printf("Entrez un mot de votre choix\n");
    scanf("%s",cp1);
    char cp2[30];
    printf("Entrez un mot de votre choix\n");
    scanf("%s",cp2);
    char *fusion = concatener(cp1, cp2);
    printf("Fusion: %s\n", fusion);
    
    inverser(fusion);
    printf("Inversé: %s\n", fusion);
    
    // Libérer
    free(copie);
    free(fusion);
    return 0;
}

char *copier_chaine(const char *src){
    int taille = strlen(src);
    char *copie = malloc((taille + 1) * sizeof(char));
    int i = 0;
    while (src[i] != '\0')
    {
        copie[i] = src[i];
        i++;
    }
    copie[i]='\0';
    return copie;
}
char *concatener(const char *s1, const char *s2){
    size_t ts1 = strlen(s1);
    size_t ts2 = strlen(s2);

    char *conc = malloc((ts1 + ts2 +1)* sizeof(char));
    
    conc[0] = '\0';
    strcat(conc,s1);
    strcat(conc,s2);
    // ou bien 
    /*char *conc = calloc(ts1 + ts2 + 1, sizeof(char));
        // Tout est initialisé à 0 (donc '\0')
    // Pas besoin de conc[0] = '\0'

    strcat(conc, s1);
    strcat(conc, s2);*/
    return conc;
}

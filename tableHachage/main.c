#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAILLE 10

typedef struct Noeud
{
    char cle[50];
    char valeur[200];
    struct Noeud *suivant;
} Noeud;

typedef struct
{
    Noeud *cases[TAILLE];
} TableHachage;

// Fonction de hachage
int hacher(const char *cle)
{
    int hash = 0;
    for (int i = 0; cle[i] != '\0'; i++)
    {
        hash += cle[i];
        printf("%i\n",hash);
    }
    return hash % TAILLE;
}

// Initialiser la table
void init_table(TableHachage *t)
{
    memset(t->cases, 0, sizeof(t->cases));
}

// Insérer une clé/valeur
void inserer(TableHachage *t, const char *cle, const char *valeur)
{
    Noeud *nouveau = malloc(sizeof(Noeud));
    int hash = hacher(cle);
    if (nouveau == NULL)
        return;

    if (t->cases[hash] == NULL)
    {
        strcpy(nouveau->cle, cle);
        strcpy(nouveau->valeur, valeur);
        nouveau->suivant = NULL;
        t->cases[hash] = nouveau;
    }
    else
    {
        Noeud *n;
        Noeud *prev = NULL;
        for (n = t->cases[hash]; n != NULL; prev = n, n = n->suivant)
        {
            if (strcmp(n->cle, cle) == 0)
            {
                free(nouveau);
                return;
            }
            /*else{
                prev = n;
            }*/
        }
        strcpy(nouveau->cle, cle);
        strcpy(nouveau->valeur, valeur);
        nouveau->suivant = NULL;
        prev->suivant = nouveau;
    }
}

// Rechercher une clé → retourne la valeur ou NULL
char *rechercher(TableHachage *t, const char *cle)
{
    if (t == NULL)
        return NULL;
    int hash = hacher(cle);

    Noeud *noeud = t->cases[hash];
    if (noeud == NULL)
    {
        return NULL;
    }
    else if (strcmp(noeud->cle, cle) == 0)
    {
        return noeud->valeur;
    }
    else
    {
        for (Noeud *i = t->cases[hash]->suivant; i != NULL; i = i->suivant)
        {
            if (strcmp(i->cle, cle) == 0)
            {
                return i->valeur;
            }
        }
    }
    return NULL;
}

// Afficher toute la table
void afficher(TableHachage *t)
{
    if (t == NULL)
    {
        return;
    }
    else
    {
        for (int i = 0; i < TAILLE; i++)
        {
            if (t->cases[i] == NULL)
            {
                printf("%d: VIDE\n", i + 1);
            }
            else
            {
                if (t->cases[i]->suivant == NULL)
                {
                    printf("%d: %s -> %s \n", i + 1, t->cases[i]->cle, t->cases[i]->valeur);
                }
                else
                {
                    printf("%d: %s -> %s \n", i + 1, t->cases[i]->cle, t->cases[i]->valeur);
                    int o = 1;
                    for (Noeud *n = t->cases[i]->suivant; n != NULL; n = n->suivant)
                    {
                        printf("    %d.%d: %s -> %s \n", i + 1, o, n->cle, n->valeur);
                        o++;
                    }
                }
            }
        }
    }
    
}

// Libérer la mémoire
void liberer(TableHachage *t)
{
    if (t == NULL)
    {
        return;
    }
    else
    {
        for (int i = 0; i < TAILLE; i++)
        {
            if (t->cases[i] != NULL)
            {
                if (t->cases[i]->suivant != NULL)
                {
                    Noeud *n = t->cases[i]->suivant;
                    while (n != NULL)
                    {
                        Noeud *temp = n->suivant;
                        free(n);
                        n = temp;
                    }
                    free(t->cases[i]);
                }
                else
                {
                    free(t->cases[i]);
                }
            }
        }
    }
}

int main()
{
    TableHachage t;
    init_table(&t);

    inserer(&t, "chat", "Animal domestique qui miaule");
    inserer(&t, "arbre", "Plante avec un tronc et des branches");
    inserer(&t, "voiture", "Véhicule à 4 roues");
    inserer(&t, "zebre", "Animal rayé noir et blanc");
    inserer(&t, "banane", "Fruit jaune");

    printf("=== Table complète ===\n");
    afficher(&t);

    printf("\n=== Recherche ===\n");
    char *res = rechercher(&t, "chat");
    if (res)
        printf("chat : %s\n", res);
    else
        printf("chat : Non trouvé\n");

    res = rechercher(&t, "lion");
    if (res)
        printf("lion : %s\n", res);
    else
        printf("lion : Non trouvé\n");

    liberer(&t);
    return 0;
}
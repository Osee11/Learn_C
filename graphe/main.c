#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX 10
#define ERROR -1

typedef struct {
    char noms[MAX][50];   // noms des sommets
    int matrice[MAX][MAX]; // matrice d'adjacence
    int nb_sommets;
} Graphe;


// Initialiser le graphe
void init_graphe(Graphe *g) { 
    memset(g->matrice,0,sizeof(g->matrice));
    memset(g->noms,0,sizeof(g->noms));
    g->nb_sommets = 0;
}


// Ajouter un sommet
int ajouter_sommet(Graphe *g, const char *nom) { 
    if(g == NULL) {return ERROR;}
    else{
         strcpy(g->noms[g->nb_sommets],nom);
         g->nb_sommets++;
         return g->nb_sommets -1;
    }

}

// Ajouter une arête entre deux sommets
void ajouter_arete(Graphe *g, int a, int b) { 
    if(g == NULL){return;}
    else{
        g->matrice[a][b] = 1;
        g->matrice[b][a] = 1;
    }
}

// Afficher la matrice
void afficher_matrice(Graphe *g) { 
    if(g == NULL){return;}
    else{
        for(int i = 0;i < g->nb_sommets;i++){
            printf("   %s",g->noms[i]);
        }
        printf("\n");
        for(int i = 0;i < g->nb_sommets;i++){
            printf("%s",g->noms[i]);
            for(int j = 0; j < g->nb_sommets;j++){
            printf("  %d ",g->matrice[i][j]);
            }
            printf("\n");
        }
    }
}

// BFS - parcours en largeur
void bfs(Graphe *g, int depart) { 
    int File[MAX];
    int debut = 0,fin = 0;
    bool visite[MAX] = {false};


    File[fin++] = depart;
    visite[depart] = true;
    printf("%s\n",g->noms[depart]);

    while(debut < fin){
        int courant = File[debut++];
        for(int voisin = 0;voisin < g->nb_sommets;voisin++){
            if(g->matrice[courant][voisin] == 1 && !visite[voisin]){
                visite[voisin] = true;
                File[fin++] = voisin;
                printf("%s\n",g->noms[voisin]);

            }
        }
    }
}


// DFS - parcours en profondeur
void dfs(Graphe *g, int depart, bool *visite) { 
    visite[depart] = true;
    printf("%s ",g->noms[depart]);
    for(int i = 0;i < g->nb_sommets;i++){
        if(g->matrice[depart][i] == 1 && visite[i] == false){
            dfs(g,i,visite);
        }
    }
}



int main() {
    Graphe g;
    init_graphe(&g);

    int a = ajouter_sommet(&g, "A");
    int b = ajouter_sommet(&g, "B");
    int c = ajouter_sommet(&g, "C");
    int d = ajouter_sommet(&g, "D");

    ajouter_arete(&g, a, b);
    ajouter_arete(&g, a, c);
    ajouter_arete(&g, b, d);
    ajouter_arete(&g, c, d);

    afficher_matrice(&g);

    printf("\nBFS depuis A : ");
    bfs(&g, a);
    printf("\n");

    bool visite[MAX] = {false};
    printf("DFS depuis A : ");
    dfs(&g, a, visite);
    printf("\n");

    return 0;
}
/*```

---

## 💡 Avant de coder

**BFS** (largeur) utilise une **file** — on explore niveau par niveau :
```
A → B, C → D
```

**DFS** (profondeur) utilise la **récursivité** — on va le plus loin possible :
```
A → B → D → C*/
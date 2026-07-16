#include <stdio.h>

void dire_bonjour() {
    printf("Bonjour !\n");
}

void dire_aurevoir() {
    printf("Au revoir !\n");
}

int additionner(int a, int b) {
    return a + b;
}

int soustraire(int a, int b) {
    return a - b;
}
void appliquer(void(*x)(char*),char *nom){
    x(nom);
}

void sayhello(char *nom){
    printf("Hello %s\n",nom);
}



int main() {
    // Étape 1 : pointeur vers fonction sans paramètres
    void (*saluer)(void) = NULL;
    saluer = dire_bonjour;
    saluer();               // TODO : appelle dire_bonjour
    saluer = dire_aurevoir;
    saluer();               // TODO : appelle dire_aurevoir

    // Étape 2 : pointeur vers fonction avec paramètres
    int (*operation)(int, int) = NULL;
    operation = additionner;
    printf("%d\n", operation(3, 4));  // TODO : affiche 7
    operation = soustraire;
    printf("%d\n", operation(10, 3)); // TODO : affiche 7

    // Étape 3 : passer un pointeur de fonction en paramètre
    // TODO : on va créer une fonction appliquer()
    appliquer(sayhello,"Osee");
    
    return 0;
}
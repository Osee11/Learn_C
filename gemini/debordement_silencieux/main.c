#include <stdio.h>

#define MAX_SERVEURS 10
int serveurs_ids[MAX_SERVEURS];
void initialiser_systeme() {
    //int serveurs_ids[MAX_SERVEURS];
    
    // Initialisation des identifiants
    for (int i = 0; i < MAX_SERVEURS; i++) {
        serveurs_ids[i] = 100 + i;
        printf("Serveur %d initialisé.\n", i+1);
    }
}

int main() {
    initialiser_systeme();
    return 0;
}
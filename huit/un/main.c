#include <time.h>
#include <stdio.h>
#include <stdlib.h>

/*
gcc main.c -o m
./m
*/

void ajouter_entree_journal(const char *message) {
    FILE *fichier = fopen("journal.txt", "a");
    if (!fichier) return;

    time_t maintenant = time(NULL);
    struct tm *date = localtime(&maintenant);
    

    char buffer[50];
    strftime(buffer, sizeof(buffer), "[%Y-%m-%d %H:%M:%S] ", date);

    fprintf(fichier, "%s%s\n", buffer, message);
    fclose(fichier);
}

int main() {
    ajouter_entree_journal("Début du programme");
    ajouter_entree_journal("Tâche effectuée");
    ajouter_entree_journal("Fin du programme");
    return 0;
}

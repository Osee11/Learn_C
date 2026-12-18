#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

/*
gcc main.c -o m
./m
*/
/*
Voici le rôle et l'utilisation de chacune de ces fonctions de la bibliothèque <time.h> en C. Elles permettent toutes de manipuler le temps, mais travaillent avec deux formats principaux :

Le temps brut (time_t) : Un grand nombre entier représentant le nombre de secondes écoulées depuis le 1er janvier 1970 (le Timestamp Unix).

Le temps décomposé (struct tm) : Une structure contenant des champs séparés pour l'année, le mois, le jour, l'heure, la minute, etc.

difftime : Calculer la différence entre deux instants
Rôle : Elle calcule la différence exacte entre deux repères temporels time_t (time_end - time_start).

Particularité : Elle renvoie toujours le résultat sous forme de nombre à virgule (double), exprimé en secondes.

Utilisation : Parfaite pour mesurer la durée d'exécution d'un bloc de code, d'un traitement lourd, ou pour calculer l'âge d'un événement (ex: "Le jeton de session a été généré il y a X secondes").
*/
int main(){
    time_t debut = time(NULL);

    printf("Heure de debut : %s",ctime(&debut));

    printf("Pose de 10s\n");
    sleep(10);
    time_t fin = time(NULL);
    printf("Heure de fin : %s",ctime(&fin));

    double diff = difftime(fin,debut);
    printf("Fin avec succes avec un temps de %.0fs ecoules\n",diff);

    printf("\n--- Chronomètre ---\n");
    printf("Appuie sur Entrée pour démarrer...");
    getchar();
    
    time_t start = time(NULL);
    printf("Appuie sur Entrée pour arrêter...");
    getchar();
    
    time_t stop = time(NULL);
    printf("Tu as mis %.0f secondes!\n", difftime(stop, start));
    
    return 0;
}
#include <stdio.h>
#include <time.h>
#include <stdlib.h>

/*
gcc main.c -o m
./m
*/
/*
Voici le rôle et l'utilisation de chacune de ces fonctions de la bibliothèque <time.h> en C. Elles permettent toutes de manipuler le temps, mais travaillent avec deux formats principaux :

Le temps brut (time_t) : Un grand nombre entier représentant le nombre de secondes écoulées depuis le 1er janvier 1970 (le Timestamp Unix).

Le temps décomposé (struct tm) : Une structure contenant des champs séparés pour l'année, le mois, le jour, l'heure, la minute, etc.

ctime : Convertir le temps brut en texte lisible
Rôle : Elle prend un pointeur vers un time_t (temps brut) et le transforme directement en une chaîne de caractères (du texte) formatée et prête à être affichée.

Le format renvoyé : Le texte ressemble toujours à ça : Fri Jul 17 16:15:19 2026\n. Notez qu'elle ajoute automatiquement un saut de ligne (\n) à la fin.

Utilisation : C'est le moyen le plus rapide pour afficher l'heure locale actuelle dans un fichier de log (journal de bord) ou sur votre terminal sans vous prendre la tête avec le formatage.
*/
int main(){
    time_t maintenant = time(NULL);
    char *texte = ctime(&maintenant);
    printf("TimeStamp :%ld\n",maintenant);
    printf("Format lisible : %s",texte);
    time_t *t = malloc(sizeof(time_t));
    time(t);
    char *text = ctime(t);
    printf("%s",text);
    free(t);

}
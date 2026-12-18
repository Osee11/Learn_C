#include <stdio.h>
#include <time.h>

/*
 gmtime() - Décomposer le timestamp en UTC (temps universel)
Ce que ça fait : Identique à localtime(), mais retourne l'heure en UTC/GMT (temps universel) au 
lieu de l'heure locale
Quand l'utiliser : Pour travailler avec des heures 
universelles (serveurs, logs internationaux, astronomie)
*/

/*
gcc main.c -o m
./m
*/
/*
Voici le rôle et l'utilisation de chacune de ces fonctions de la bibliothèque <time.h> en C. Elles permettent toutes de manipuler le temps, mais travaillent avec deux formats principaux :

Le temps brut (time_t) : Un grand nombre entier représentant le nombre de secondes écoulées depuis le 1er janvier 1970 (le Timestamp Unix).

Le temps décomposé (struct tm) : Une structure contenant des champs séparés pour l'année, le mois, le jour, l'heure, la minute, etc.

gmtime : Convertir le temps brut en heure UTC (Greenwich)
Rôle : Elle prend un time_t et le décompose dans une structure struct tm, mais en utilisant le fuseau horaire de référence mondiale : l'heure UTC (Temps universel coordonné / heure de Greenwich), sans tenir compte du fuseau horaire local de votre machine.

Attention : Elle renvoie un pointeur vers une structure statique interne. Si vous rappelez la fonction, les anciennes données seront écrasées.

Utilisation : Très importante lorsque vous développez une application réseau ou un site web où des serveurs situés dans des pays différents doivent enregistrer ou comparer des dates de manière synchronisée, sans biais lié au fuseau horaire local.
*/
int main() {
    time_t maintenant = time(NULL);
    
    // Heure locale
    struct tm *local = localtime(&maintenant);
    printf("=== Heure LOCALE ===\n");
    printf("%02d:%02d:%02d\n", 
           local->tm_hour, local->tm_min, local->tm_sec);
    printf("%02d/%02d/%04d\n\n", 
           local->tm_mday, local->tm_mon + 1, local->tm_year + 1900);
    
    // Heure UTC
    struct tm *utc = gmtime(&maintenant);
    printf("=== Heure UTC/GMT ===\n");
    printf("%02d:%02d:%02d\n", 
           utc->tm_hour, utc->tm_min, utc->tm_sec);
    printf("%02d/%02d/%04d\n\n", 
           utc->tm_mday, utc->tm_mon + 1, utc->tm_year + 1900);
    
    // Calculer le décalage horaire
    int decalage = local->tm_hour - utc->tm_hour;
    printf("=== Décalage ===\n");
    printf("Fuseau horaire : UTC%+d\n", decalage);
    
    // Exemple pratique : log international
    printf("\n=== Format de log ===\n");
    printf("[LOCAL] %04d-%02d-%02d %02d:%02d:%02d\n",
           local->tm_year + 1900, local->tm_mon + 1, local->tm_mday,
           local->tm_hour, local->tm_min, local->tm_sec);
    
    printf("[UTC]   %04d-%02d-%02d %02d:%02d:%02dZ\n",
           utc->tm_year + 1900, utc->tm_mon + 1, utc->tm_mday,
           utc->tm_hour, utc->tm_min, utc->tm_sec);
    
    return 0;
}
/*```

**Résultat attendu (exemple si vous êtes en France, UTC+1) :**
```
=== Heure LOCALE ===
15:30:45
30/01/2026

=== Heure UTC/GMT ===
14:30:45
30/01/2026

=== Décalage ===
Fuseau horaire : UTC+1

=== Format de log ===
[LOCAL] 2026-01-30 15:30:45
[UTC]   2026-01-30 14:30:45Z
*/
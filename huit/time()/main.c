#include <stdio.h>
#include <time.h>

/*
gcc main.c -o m
./m
*/
/*
time : Récupérer l'heure actuelle du système
Rôle : C'est le point de départ de presque toutes les opérations temporelles. Elle interroge le système pour obtenir l'heure actuelle sous forme de temps brut (time_t), c'est-à-dire le nombre de secondes écoulées depuis le 1er janvier 1970 (l'époque Unix).

Utilisation : On l'utilise généralement de deux manières équivalentes :

En récupérant la valeur de retour : actuel = time(NULL);

En passant l'adresse d'une variable : time(&actuel);

Elle sert aussi très souvent à initialiser le générateur de nombres aléatoires au début d'un programme : srand(time(NULL));.
*/
int main(){
    time_t maintenant = time(NULL);
    printf("Nombre de seconde depuis 1970 : %ld\n",maintenant);
    time_t t;
    time(&t);
    printf("Meme choses ici :%ld\n",t);
}
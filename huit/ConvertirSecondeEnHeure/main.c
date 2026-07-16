/*Très bonne question ! En C, si tu as une durée exprimée en secondes 
(par exemple int duree), tu peux la convertir en heures, minutes et
 secondes en utilisant la division entière (/) et le reste (%).

Formules de base
Heures : duree / 3600

Minutes : (duree % 3600) / 60

Secondes : duree % 60

Exemple en C
c
*/
#include <stdio.h>

int main() {
    int duree = 3672; // exemple : 3672 secondes
    int heures, minutes, secondes;

    heures   = duree / 3600;          // 1 heure
    minutes  = (duree % 3600) / 60;   // 1 minute
    secondes = duree % 60;            // 12 secondes

    printf("%d secondes = %d h %d min %d s\n", duree, heures, minutes, secondes);
    return 0;
}
//👉 Résultat : 3672 secondes = 1 h 1 min 12 s
/*
gcc main.c -o m
./m
*/
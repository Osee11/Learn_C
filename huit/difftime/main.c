#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

/*
gcc main.c -o m
./m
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
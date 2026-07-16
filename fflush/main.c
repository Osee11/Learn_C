#include <stdio.h>
#include <unistd.h>

int main() {
    printf("Chargement...");
    sleep(5);
    printf(" terminé\n");


     printf("Chargement...");
    fflush(stdout);

    sleep(5);

    printf(" terminé\n");

    printf("Entrez votre nom : ");
    fflush(stdout);
    char nom[20] = {0};
    scanf("%s", nom);

    for(int i = 5; i >= 1; i--) {
        printf("%d ", i);
        fflush(stdout);
        sleep(1);
    }

    printf("Go !\n");

    printf("Lancement en cours...");
    fflush(stdout);
    for(int i = 10;i >=0;i--){
        sleep(3);
        printf("%d ",i);
        fflush(stdout);
    }
    printf("\nLancement reussi\n");
}
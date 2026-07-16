// Crée une fonction qui échange deux entiers
#include <stdio.h>
void swap(int *a, int *b);

int main() {
    int x = 5, y = 10;
    printf("Avant: x=%d, y=%d\n", x, y);
    swap(&x, &y);
    printf("Après: x=%d, y=%d\n", x, y);
    // Résultat attendu: x=10, y=5
}
void swap(int *a, int *b){
    int c = *a;
    *a = *b;
    *b = c;
}
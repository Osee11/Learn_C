#include <stdio.h>
#include "calcul.h"

int main() {
    printf("3 + 4 = %d\n", additionner(3, 4));
    printf("10 - 3 = %d\n", soustraire(10, 3));
    printf("5 * 6 = %d\n", multiplier(5, 6));
    return 0;
}
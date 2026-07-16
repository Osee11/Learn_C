#include <stdio.h>
#include <time.h>

/*
gcc main.c -o m
./m
*/
int main(){
    time_t maintenant = time(NULL);
    printf("Nombre de seconde depuis 1970 : %ld\n",maintenant);
    time_t t;
    time(&t);
    printf("Meme choses ici :%ld\n",t);
}
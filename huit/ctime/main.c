#include <stdio.h>
#include <time.h>
#include <stdlib.h>

/*
gcc main.c -o m
./m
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
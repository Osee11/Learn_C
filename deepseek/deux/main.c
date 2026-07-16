#include <stdio.h>
#include <stdlib.h>


int main(){
    int x = 8;
    int *ptr = &x;
    int **pt = &ptr;
    printf("%p",pt);
    printf("\n");
    printf("%d\n",**pt);
    **pt = 10;
    printf("%d\n",*ptr);
    /*
    gcc main.c -o m
    ./m
    */
   int h1 = 15;
   int h2 = 30;
   int *h = malloc(2*sizeof(int));
   h[0] = h1;
   h[1] = h2;

   int hd[2] = {h1,h2};
   printf("%i\n",h1);
   for (size_t i = 0; i < 2; i++)
   {
    printf("%i\n%i\n",h[i],hd[i]);
    printf("\n");
   }
   printf("Adresse de h:%p\n",h);
   free(h);
   
}
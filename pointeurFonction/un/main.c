#include <stdio.h>
#include <stdlib.h>

int add(int x,int y){return x+y;}
int sous(int x,int y){return x-y;}
int mul(int x, int y){return x*y;}
int divi(int x,int y){return y != 0 ?x/y :0;}

typedef int ((*operateur_t)(int,int));
int calcule(int x,int y,int (*operateur)(int,int));

int main(){
    operateur_t op = add;
    printf("%d\n",op(25,35));
    printf("\n\n");
    printf("%d\n",calcule(60,36,mul));
}

int calcule(int x,int y,int (*operateur)(int,int)){
    return operateur(x,y);
}
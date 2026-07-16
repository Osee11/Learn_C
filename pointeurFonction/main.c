#include <stdlib.h>
#include <stdio.h>

int add(int x,int y){return x+y; }
int sous(int x,int y){return x-y; }
int mul(int x,int y){return x*y; }
int divi(int x,int y){return y != 0 ? x / y:0;}

int calculer(int x,int y, int (*operation)(int ,int )){
    return operation(x,y);
}
typedef int (*operation_t)(int,int);

int main(){
    int x = 20; 
    int y = 15;
   // printf("%d\n",calculer(x,y,add));
    //printf("%d\n",calculer(x,y,divi));

    int (*operation[])(int,int) = {add,sous,mul,divi};
    char operateur [] = {'+','-','*','/'};

    for (size_t i = 0; i < 4; i++)
    {
        printf("%d %c %d = %d\n",x,operateur[i],y,calculer(x,y,operation[i]));
    }

    printf("\n\n");

    operation_t op[] = {add,sous,mul,divi};

    for (size_t i = 0; i < 4; i++)
    {
        printf("%d %c %d = %d\n",x,operateur[i],y,op[i](x,y));
    }
    
    
}
